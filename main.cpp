#include "main.h"

namespace {

thread_local const DecompilerCallbacks* activeCallbacks = nullptr;
thread_local bool isProgressBarActive = false;

std::string string_to_lowercase(const std::string& string) {
	std::string lowercaseString = string;

	for (uint32_t i = lowercaseString.size(); i--;) {
		if (lowercaseString[i] < 'A' || lowercaseString[i] > 'Z') continue;
		lowercaseString[i] += 'a' - 'A';
	}

	return lowercaseString;
}

std::string normalize_extension(std::string extension) {
	if (extension.empty()) return extension;
	if (extension.front() != '.') extension.insert(extension.begin(), '.');
	return string_to_lowercase(extension);
}

bool path_is_inside(const std::filesystem::path& child, const std::filesystem::path& parent) {
	const std::filesystem::path normalizedChild = std::filesystem::weakly_canonical(child);
	const std::filesystem::path normalizedParent = std::filesystem::weakly_canonical(parent);
	auto childIterator = normalizedChild.begin();
	auto parentIterator = normalizedParent.begin();

	for (; parentIterator != normalizedParent.end(); ++parentIterator, ++childIterator) {
		if (childIterator == normalizedChild.end() || *childIterator != *parentIterator) return false;
	}

	return true;
}

struct FileJob {
	std::filesystem::path inputPath;
	std::filesystem::path outputPath;
};

std::vector<FileJob> collect_file_jobs(const DecompilerOptions& options, const std::filesystem::path& inputPath, const std::filesystem::path& outputRoot) {
	const std::string extensionFilter = normalize_extension(options.extensionFilter);
	std::vector<FileJob> jobs;

	const auto should_decompile = [&extensionFilter](const std::filesystem::path& path)->bool {
		if (extensionFilter.empty()) return true;
		return string_to_lowercase(path.extension().string()) == extensionFilter;
	};

	const auto output_path_for = [&outputRoot](const std::filesystem::path& relativePath)->std::filesystem::path {
		std::filesystem::path outputPath = outputRoot / relativePath;
		outputPath.replace_extension(".lua");
		return outputPath;
	};

	if (std::filesystem::is_regular_file(inputPath)) {
		if (should_decompile(inputPath)) jobs.emplace_back(FileJob{
			.inputPath = inputPath,
			.outputPath = output_path_for(inputPath.filename())
		});
		return jobs;
	}

	for (const std::filesystem::directory_entry& entry : std::filesystem::recursive_directory_iterator(inputPath)) {
		if (!entry.is_regular_file()) continue;
		if (path_is_inside(entry.path(), outputRoot)) continue;
		if (!should_decompile(entry.path())) continue;

		jobs.emplace_back(FileJob{
			.inputPath = entry.path(),
			.outputPath = output_path_for(std::filesystem::relative(entry.path(), inputPath))
		});
	}

	return jobs;
}

std::filesystem::path default_output_root_for(const std::filesystem::path& inputPath) {
	if (std::filesystem::is_directory(inputPath)) return inputPath / "output";
	return inputPath.parent_path() / "output";
}

} // namespace

DecompilerResult run_decompiler(const DecompilerOptions& options, const DecompilerCallbacks& callbacks) {
	DecompilerResult result;
	activeCallbacks = &callbacks;

	try {
		const std::filesystem::path inputPath = std::filesystem::absolute(options.inputPath);
		const std::filesystem::path outputRoot = options.outputPath.empty()
			? default_output_root_for(inputPath)
			: std::filesystem::absolute(options.outputPath);

		assert(std::filesystem::exists(inputPath), "Failed to open input path: " + inputPath.string(), inputPath.string(), DEBUG_INFO);
		assert(std::filesystem::is_directory(inputPath) || std::filesystem::is_regular_file(inputPath),
			"Input path must be a file or folder", inputPath.string(), DEBUG_INFO);

		const std::vector<FileJob> jobs = collect_file_jobs(options, inputPath, outputRoot);
		assert(jobs.size(), "No files " + (options.extensionFilter.size() ? "with extension " + normalize_extension(options.extensionFilter) + " " : "") + "found in path: " + inputPath.string(),
			inputPath.string(), DEBUG_INFO);

		for (uint32_t i = 0; i < jobs.size(); i++) {
			const FileJob& job = jobs[i];
			std::filesystem::create_directories(job.outputPath.parent_path());

			if (!options.forceOverwrite && std::filesystem::exists(job.outputPath)) {
				OverwriteAction action = OverwriteAction::Skip;
				if (callbacks.confirmOverwrite) action = callbacks.confirmOverwrite(job.outputPath.string());

				if (action == OverwriteAction::Cancel) {
					result.cancelled = true;
					break;
				}

				if (action == OverwriteAction::Skip) {
					print("File skipped: " + job.outputPath.string());
					result.filesSkipped++;
					continue;
				}
			}

			try {
				Bytecode bytecode(job.inputPath.string());
				Ast ast(bytecode, options.ignoreDebugInfo, options.minimizeDiffs);
				Lua lua(bytecode, ast, job.outputPath.string(), true, options.minimizeDiffs, options.unrestrictedAscii);

				print("--------------------\nInput file: " + bytecode.filePath + "\nReading bytecode...");
				bytecode();
				print("Building ast...");
				ast();
				print("Writing lua source...");
				lua();
				print("Output file: " + lua.filePath);
				result.filesProcessed++;
			} catch (const Error& error) {
				erase_progress_bar();

				ErrorAction action = callbacks.confirmError ? callbacks.confirmError(error) : ErrorAction::Continue;

				if (action == ErrorAction::Cancel) {
					result.cancelled = true;
					break;
				}

				if (action == ErrorAction::Retry) {
					print("Retrying...");
					i--;
					continue;
				}

				print("\nError running " + error.function + "\nSource: " + error.source + ":" + error.line + "\n\n" + error.message);
				print("File skipped.");
				result.filesSkipped++;
			}
		}

		print("--------------------\n" + (result.filesSkipped ? "Failed to decompile " + std::to_string(result.filesSkipped) + " file" + (result.filesSkipped > 1 ? "s" : "") + ".\n" : "") + (result.cancelled ? "Aborted!" : "Done!"));
	} catch (const Error& error) {
		activeCallbacks = nullptr;
		throw error;
	} catch (const std::exception& exception) {
		activeCallbacks = nullptr;
		throw Error{
			.message = exception.what(),
			.filePath = options.inputPath,
			.function = __FUNCTION__,
			.source = __FILE__,
			.line = std::to_string(__LINE__)
		};
	}

	activeCallbacks = nullptr;
	return result;
}

void print(const std::string& message) {
	if (activeCallbacks && activeCallbacks->log) {
		activeCallbacks->log(message + '\n');
		return;
	}

	std::cout << message << '\n';
}

void print_progress_bar(const double& progress, const double& total) {
	isProgressBarActive = true;
	if (activeCallbacks && activeCallbacks->progress) activeCallbacks->progress(progress, total);
}

void erase_progress_bar() {
	if (!isProgressBarActive) return;
	isProgressBarActive = false;
}

void assert(const bool& assertion, const std::string& message, const std::string& filePath, const std::string& function, const std::string& source, const uint32_t& line) {
	if (!assertion) throw Error{
		.message = message,
		.filePath = filePath,
		.function = function,
		.source = source,
		.line = std::to_string(line)
	};
}

std::string byte_to_string(const uint8_t& byte) {
	char string[] = "0x00";
	uint8_t digit;

	for (uint8_t i = 2; i--;) {
		digit = (byte >> i * 4) & 0xF;
		string[3 - i] = digit >= 0xA ? 'A' + digit - 0xA : '0' + digit;
	}

	return string;
}
