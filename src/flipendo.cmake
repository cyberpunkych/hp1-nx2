# Flipendo's own code, outside the SurrealEngine subtree so upstream merges never touch it. Included from
# engine/CMakeLists.txt (one flipendo: line).
# Flipendo's version, shown in the window title and the log: -DFLIPENDO_VERSION=<tag> (the release workflow passes
# the tag), else git describe of this repository (v1.1-17-g9c0a8ed between releases), else "dev". Without the
# leading v. Read when CMake configures; a commit or checkout reconfigures through .git/logs/HEAD.
set(FLIPENDO_VERSION "" CACHE STRING "Flipendo version (release tag); empty = git describe")
set(FLIPENDO_VERSION_STRING "${FLIPENDO_VERSION}")
if(NOT FLIPENDO_VERSION_STRING)
	find_package(Git QUIET)
	if(GIT_FOUND)
		execute_process(COMMAND ${GIT_EXECUTABLE} describe --tags --always --dirty
			WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/.. OUTPUT_VARIABLE FLIPENDO_VERSION_STRING
			OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
	endif()
	if(EXISTS ${CMAKE_CURRENT_LIST_DIR}/../.git/logs/HEAD)
		set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CMAKE_CURRENT_LIST_DIR}/../.git/logs/HEAD)
	endif()
endif()
if(NOT FLIPENDO_VERSION_STRING)
	set(FLIPENDO_VERSION_STRING "dev")
endif()
string(REGEX REPLACE "^v([0-9])" "\\1" FLIPENDO_VERSION_STRING "${FLIPENDO_VERSION_STRING}")
message(STATUS "Flipendo version: ${FLIPENDO_VERSION_STRING}")

include(${CMAKE_CURRENT_LIST_DIR}/knowwonder/knowwonder.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/hp1/hp1.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/hp2/hp2.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/tests/tests.cmake)

# Play-build USB capture. The SDK is consumed from ../nx2-capture-sdk; it is not copied in.
if(FLIPENDO_SWITCH2 AND FLIPENDO_NX2_CAPTURE)
	set(NX2_CAPTURE_SDK "${FLIPENDO_NX2_SDK}")
	if(NOT EXISTS "${NX2_CAPTURE_SDK}/src/usb_device.c")
		message(FATAL_ERROR "FLIPENDO_NX2_CAPTURE needs ${NX2_CAPTURE_SDK}")
	endif()
	set(NX2_CAPTURE_SOURCES
		${CMAKE_CURRENT_LIST_DIR}/nx2capture/flipendo_nx2_capture.cpp
		${NX2_CAPTURE_SDK}/src/usb_device.c
		${NX2_CAPTURE_SDK}/src/usb_proto.c
		${NX2_CAPTURE_SDK}/src/video.c
		${NX2_CAPTURE_SDK}/src/capture.c
		${NX2_CAPTURE_SDK}/src/capture_vk.c)
	set(SURREALCOMMON_SOURCES ${SURREALCOMMON_SOURCES} ${NX2_CAPTURE_SOURCES})
	set(SURREALCOMMON_LIBS ${SURREALCOMMON_LIBS} jpeg z m)
	set_source_files_properties(
		${CMAKE_CURRENT_LIST_DIR}/nx2capture/flipendo_nx2_capture.cpp
		${NX2_CAPTURE_SDK}/src/usb_device.c
		${NX2_CAPTURE_SDK}/src/usb_proto.c
		${NX2_CAPTURE_SDK}/src/video.c
		${NX2_CAPTURE_SDK}/src/capture.c
		${NX2_CAPTURE_SDK}/src/capture_vk.c
		PROPERTIES INCLUDE_DIRECTORIES "${NX2_CAPTURE_SDK}/include;/opt/devkitpro/portlibs/switch2/include;/opt/devkitpro/portlibs/switch/include")
	set_source_files_properties(
		${NX2_CAPTURE_SDK}/src/usb_device.c
		${NX2_CAPTURE_SDK}/src/usb_proto.c
		${NX2_CAPTURE_SDK}/src/video.c
		${NX2_CAPTURE_SDK}/src/capture.c
		${NX2_CAPTURE_SDK}/src/capture_vk.c
		PROPERTIES COMPILE_FLAGS "-std=gnu11")
endif()
