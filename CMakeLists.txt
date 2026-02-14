cmake_minimum_required(VERSION 3.26)

project(FileSystem LANGUAGES C CXX)

# Targeting x32 building!!!
if(MSVC)
	set(CMAKE_GENERATOR_PLATFORM "Win32" CACHE STRING "" FORCE)
else()
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -m32")
	set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -m32")
	set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -m32")
	set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -m32")
	set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} -m32")
endif()

# Only Debug and Release building
set(CMAKE_CONFIGURATION_TYPES "Debug;Release" CACHE STRING "" FORCE)

# Moving ALL_BUILD and ZERO_CHECK folders to our folder...
set(CMAKE_VS_SOLUTION_FOLDER "CMake Miscellaneous")

# The projects are in the order of building
add_subdirectory(filesystem)

# Disable warning messages in project
if(MSVC)
    add_definitions(/wd4068) # For MSVC
else()
    add_compile_options(-w) # For clang or GCC
endif()