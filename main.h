/*
Requirements:
  macOS
  Xcode / Clang
  C++20
  Default char is unsigned (-funsigned-char)
*/

#if !defined(_CHAR_UNSIGNED) && !defined(__CHAR_UNSIGNED__)
#error Default char is not unsigned!
#endif

#include <bit>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#ifdef assert
#undef assert
#endif

#define DEBUG_INFO __FUNCTION__, __FILE__, __LINE__

constexpr char PROGRAM_NAME[] = "LuaJIT Decompiler v2";
constexpr uint64_t DOUBLE_SIGN = 0x8000000000000000;
constexpr uint64_t DOUBLE_EXPONENT = 0x7FF0000000000000;
constexpr uint64_t DOUBLE_FRACTION = 0x000FFFFFFFFFFFFF;
constexpr uint64_t DOUBLE_SPECIAL = DOUBLE_EXPONENT;
constexpr uint64_t DOUBLE_NEGATIVE_ZERO = DOUBLE_SIGN;

struct Error {
	const std::string message;
	const std::string filePath;
	const std::string function;
	const std::string source;
	const std::string line;
};

enum class OverwriteAction {
	Overwrite,
	Skip,
	Cancel
};

enum class ErrorAction {
	Cancel,
	Retry,
	Continue
};

struct DecompilerOptions {
	std::string inputPath;
	std::string outputPath;
	std::string extensionFilter;
	bool forceOverwrite = false;
	bool ignoreDebugInfo = false;
	bool minimizeDiffs = false;
	bool unrestrictedAscii = false;
};

struct DecompilerCallbacks {
	std::function<void(const std::string&)> log;
	std::function<void(double, double)> progress;
	std::function<OverwriteAction(const std::string&)> confirmOverwrite;
	std::function<ErrorAction(const Error&)> confirmError;
};

struct DecompilerResult {
	bool cancelled = false;
	uint32_t filesProcessed = 0;
	uint32_t filesSkipped = 0;
};

DecompilerResult run_decompiler(const DecompilerOptions& options, const DecompilerCallbacks& callbacks = {});

void print(const std::string& message);
void print_progress_bar(const double& progress = 0, const double& total = 100);
void erase_progress_bar();
void assert(const bool& assertion, const std::string& message, const std::string& filePath, const std::string& function, const std::string& source, const uint32_t& line);
std::string byte_to_string(const uint8_t& byte);

class Bytecode;
class Ast;
class Lua;

#include "bytecode/bytecode.h"
#include "ast/ast.h"
#include "lua/lua.h"
