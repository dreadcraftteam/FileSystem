#
# FILESYSTEM PROJECT FILE
#

project(filesystem)

#Include(../uscripts/uengine_static_lib.cmake)

set(CPP_SOURCES
	filesystem.cpp
)

set(H_SOURCES
	${CMAKE_SOURCE_DIR}/include/filesystem/filesystem.h
	filesystem_consts.h
)

source_group("Source Files" FILES ${CPP_SOURCES})
source_group("Header Files" FILES ${H_SOURCES})

add_library(${PROJECT_NAME} STATIC ${CPP_SOURCES} ${H_SOURCES})

# Include directories:
target_include_directories(${PROJECT_NAME} 
                            PRIVATE

                            ${CMAKE_SOURCE_DIR}/include/
)

# Linking libraries:
target_link_libraries(${PROJECT_NAME} 
                      PRIVATE
)

if(MSVC)
	target_compile_definitions(${PROJECT_NAME} PRIVATE _WIN32)
	set_target_properties(${PROJECT_NAME} PROPERTIES
		VS_PLATFORM_TOOLSET "v143"
		COMPILE_FLAGS "/arch:SSE2"
	)
endif()

if(MSVC)
	set_target_properties(${PROJECT_NAME} PROPERTIES 
		ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/lib/"
	)
else()
	set_target_properties(${PROJECT_NAME} PROPERTIES 
		ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/lib/linux32/"
	)
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES 
	ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}/lib/"
	ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/lib/"
)

if(MSVC)
	set_target_properties(${PROJECT_NAME} PROPERTIES 
		ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}/lib/"
		ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/lib/"
	)
else()
	set_target_properties(${PROJECT_NAME} PROPERTIES 
		ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}/lib/linux32/"
		ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/lib/linux32/"
	)
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES PREFIX "")

if(NOT MSVC)
	target_compile_options(${PROJECT_NAME} PRIVATE -fPIC)
endif()