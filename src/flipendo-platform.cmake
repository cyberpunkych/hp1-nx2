# Flipendo platform flags. Included from src/engine/CMakeLists.txt before subdirectories so SurrealWidgets
# sees the same options. Switch 2 (ounce-devkit, CMAKE_SYSTEM_NAME NintendoSwitch) is an explicit platform:
# no X11, XInput, fontconfig, gio, ALSA, or UNIX-socket extras.

if(NINTENDO_SWITCH OR NINTENDO_SWITCH2 OR CMAKE_SYSTEM_NAME STREQUAL "NintendoSwitch")
	set(FLIPENDO_SWITCH2 TRUE)
else()
	set(FLIPENDO_SWITCH2 FALSE)
endif()

if(FLIPENDO_SWITCH2)
	set(_flipendo_discord_default OFF)
	set(_flipendo_desktop_default OFF)
else()
	set(_flipendo_discord_default ON)
	set(_flipendo_desktop_default ON)
endif()

option(FLIPENDO_ENABLE_DISCORD "Discord Rich Presence over desktop IPC" ${_flipendo_discord_default})
option(FLIPENDO_DESKTOP_EXTRAS "Build SurrealEditor and SurrealDebugger" ${_flipendo_desktop_default})
option(FLIPENDO_SWITCH2_DIAG "Switch 2 diagnostic build: startup.log, no MSAA, no optional gfx/audio" OFF)
option(FLIPENDO_NX2_CAPTURE "Switch 2 play build: start the NX2Capture USB transport" OFF)
set(FLIPENDO_NX2_SDK "${CMAKE_CURRENT_LIST_DIR}/../../nx2-capture-sdk" CACHE PATH "nx2-capture-sdk consumed by the Switch play build")

include_directories(${CMAKE_CURRENT_LIST_DIR}/nx2capture)

if(FLIPENDO_SWITCH2)
	message(STATUS "Flipendo platform: Nintendo Switch 2")
	add_compile_definitions(FLIPENDO_SWITCH2)
	if(NOT FLIPENDO_ENABLE_DISCORD)
		add_compile_definitions(FLIPENDO_ENABLE_DISCORD=0)
	endif()
	if(FLIPENDO_SWITCH2_DIAG)
		message(STATUS "Flipendo Switch 2 diagnostic build")
		add_compile_definitions(FLIPENDO_SWITCH2_DIAG)
	endif()
	if(FLIPENDO_NX2_CAPTURE)
		message(STATUS "Flipendo Switch 2 NX2Capture USB consumer")
		add_compile_definitions(FLIPENDO_NX2_CAPTURE)
		include_directories(${FLIPENDO_NX2_SDK}/include)
	endif()
endif()
