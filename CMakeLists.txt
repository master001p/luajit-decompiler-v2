cmake_minimum_required(VERSION 3.24)

project(LuaJITDecompiler LANGUAGES CXX OBJCXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_OBJCXX_STANDARD 20)
set(CMAKE_OBJCXX_STANDARD_REQUIRED ON)
set(CMAKE_OBJCXX_EXTENSIONS OFF)

add_executable(LuaJITDecompiler MACOSX_BUNDLE
	MacApp.mm
	main.cpp
	ast/ast.cpp
	bytecode/bytecode.cpp
	bytecode/prototype.cpp
	lua/lua.cpp
)

target_compile_options(LuaJITDecompiler PRIVATE
	-funsigned-char
)

target_link_libraries(LuaJITDecompiler PRIVATE
	"-framework Cocoa"
)

set_target_properties(LuaJITDecompiler PROPERTIES
	MACOSX_BUNDLE_BUNDLE_NAME "LuaJIT Decompiler v2"
	MACOSX_BUNDLE_GUI_IDENTIFIER "com.luajit-decompiler.v2"
	MACOSX_BUNDLE_COPYRIGHT "LuaJIT Decompiler v2"
	XCODE_ATTRIBUTE_CLANG_ENABLE_OBJC_ARC YES
	XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.luajit-decompiler.v2"
	XCODE_ATTRIBUTE_MACOSX_DEPLOYMENT_TARGET "12.0"
)
