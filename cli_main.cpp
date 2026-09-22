// Minimal CLI entry point that bypasses the Cocoa/AppKit GUI (MacApp.mm) so
// the decompiler can be built and run headlessly for verification purposes.
//
// Usage: lujd_cli <input file or dir> <output dir> [--force] [--ignore-debug] [--minimize-diffs] [--unrestricted-ascii]
#include "main.h"

int main(int argc, const char* argv[]) {
	std::cout.setf(std::ios::unitbuf);
	if (argc < 3) {
		std::cerr << "usage: " << argv[0] << " <input> <output> [--force] [--ignore-debug] [--minimize-diffs] [--unrestricted-ascii]\n";
		return 1;
	}

	DecompilerOptions options;
	options.inputPath = argv[1];
	options.outputPath = argv[2];

	for (int i = 3; i < argc; i++) {
		const std::string arg = argv[i];
		if (arg == "--force") options.forceOverwrite = true;
		else if (arg == "--ignore-debug") options.ignoreDebugInfo = true;
		else if (arg == "--minimize-diffs") options.minimizeDiffs = true;
		else if (arg == "--unrestricted-ascii") options.unrestrictedAscii = true;
	}

	DecompilerCallbacks callbacks;
	callbacks.log = [](const std::string& message) { std::cout << message; };
	callbacks.confirmOverwrite = [](const std::string&) { return OverwriteAction::Overwrite; };
	callbacks.confirmError = [](const Error& error) {
		std::cout << "\n[ERROR] " << error.function << " (" << error.source << ":" << error.line << ")\n" << error.message << "\n";
		return ErrorAction::Continue;
	};

	try {
		DecompilerResult result = run_decompiler(options, callbacks);
		std::cout << "\nprocessed=" << result.filesProcessed << " skipped=" << result.filesSkipped << " cancelled=" << result.cancelled << "\n";
		return result.filesSkipped ? 2 : 0;
	} catch (const Error& error) {
		std::cerr << "\n[FATAL] " << error.function << " (" << error.source << ":" << error.line << ")\n" << error.message << "\n";
		return 1;
	}
}
