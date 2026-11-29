cmake_minimum_required(VERSION 3.20)

if(CMAKE_BUILD_TYPE STREQUAL "Release")	
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Os -fdata-sections -ffunction-sections -fno-ident" CACHE STRING "C++ Compiler flags" FORCE)
	if (WIN32)
		set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mwindows" CACHE STRING "C++ Compiler flags" FORCE)
	endif()
	set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -lm -static-libstdc++ -static-libgcc -fPIC -fno-ident -s -Wl,--gc-sections" CACHE STRING "EXE link flags" FORCE)
endif()

project(shader-compiler)

add_executable(shader-compiler
	"main.cpp"
)
