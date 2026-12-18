cmake_minimum_required(VERSION 3.16)

project(chess
	VERSION 0.1.0
	DESCRIPTION "Chess Project"
	LANGUAGES CXX
)

# ---------------------------------------------------------------------------
# Standard C++ e impostazioni globali
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Genera compile_commands.json (utile per clangd, IntelliSense, ecc.)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Build type di default: Debug se non specificato
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	set(CMAKE_BUILD_TYPE Debug CACHE STRING "Tipo di build" FORCE)
	set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelWithDebInfo MinSizeRel)
endif()

# Directory di output ordinate
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")



file(GLOB_RECURSE CHESS_SOURCES CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

file(GLOB_RECURSE CHESS_HEADERS CONFIGURE_DEPENDS
	"${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)


add_executable(chess ${CHESS_SOURCES} ${CHESS_HEADERS})

target_include_directories(chess PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/src"
	"${CMAKE_CURRENT_SOURCE_DIR}/include"
)

if(MSVC)
	target_compile_options(chess PRIVATE /W4 /permissive-)
else()
	target_compile_options(chess PRIVATE -Wall -Wextra -Wpedantic)
endif()

# ---------------------------------------------------------------------------
# SDL3 + SDL3_ttf
#
# Ordine di ricerca:
#   1. pacchetto CMake del sistema (find_package)
#   2. pkg-config
#   3. FetchContent: se non vengono trovate, SDL3 e SDL3_ttf vengono
#      scaricate e compilate automaticamente (statiche, dentro build/).
#
# Per forzare il download anche se il sistema le ha già:
#   cmake -S . -B build -DCHESS_FORCE_FETCH_SDL=ON
# ---------------------------------------------------------------------------
include(FetchContent)

option(CHESS_FORCE_FETCH_SDL
	"Scarica e compila SDL3/SDL3_ttf con FetchContent anche se presenti nel sistema"
	OFF
)

set(CHESS_SDL3_TARGET "")
set(CHESS_SDL3_TTF_TARGET "")

if(NOT CHESS_FORCE_FETCH_SDL)
	find_package(SDL3 CONFIG QUIET)
	find_package(SDL3_ttf CONFIG QUIET)

	if(NOT TARGET SDL3::SDL3 OR NOT TARGET SDL3_ttf::SDL3_ttf)
		find_package(PkgConfig QUIET)
		if(PkgConfig_FOUND)
			pkg_check_modules(SDL3 QUIET IMPORTED_TARGET sdl3)
			pkg_check_modules(SDL3_TTF QUIET IMPORTED_TARGET sdl3-ttf)
		endif()
	endif()

	if(TARGET SDL3::SDL3)
		set(CHESS_SDL3_TARGET SDL3::SDL3)
	elseif(TARGET PkgConfig::SDL3)
		set(CHESS_SDL3_TARGET PkgConfig::SDL3)
	endif()

	if(TARGET SDL3_ttf::SDL3_ttf)
		set(CHESS_SDL3_TTF_TARGET SDL3_ttf::SDL3_ttf)
	elseif(TARGET PkgConfig::SDL3_TTF)
		set(CHESS_SDL3_TTF_TARGET PkgConfig::SDL3_TTF)
	endif()
endif()

# Fallback: scarica e compila le due librerie come sottoprogetti statici.
if(NOT CHESS_SDL3_TARGET OR NOT CHESS_SDL3_TTF_TARGET)
	if(CHESS_FORCE_FETCH_SDL)
		message(STATUS "CHESS_FORCE_FETCH_SDL attivo: download e build di SDL3/SDL3_ttf con FetchContent")
	else()
		message(STATUS "SDL3/SDL3_ttf non trovate nel sistema: download e build con FetchContent")
	endif()

	# Opzioni SDL3 (devono essere impostate prima di MakeAvailable)
	set(SDL_SHARED OFF CACHE BOOL "" FORCE)
	set(SDL_STATIC ON CACHE BOOL "" FORCE)
	set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
	set(SDL_TESTS OFF CACHE BOOL "" FORCE)
	set(SDL_INSTALL OFF CACHE BOOL "" FORCE)
	set(SDL_UNINSTALL OFF CACHE BOOL "" FORCE)

	# Opzioni SDL3_ttf
	set(SDLTTF_SAMPLES OFF CACHE BOOL "" FORCE)
	set(SDLTTF_INSTALL OFF CACHE BOOL "" FORCE)
	# SDLTTF_VENDORED non viene forzata: su Linux/macOS usa freetype/harfbuzz
	# di sistema, su MSVC/Android quelle incluse nei sorgenti scaricati.

	FetchContent_Declare(SDL3
		GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
		GIT_TAG release-3.4.22
		GIT_SHALLOW TRUE
	)
	FetchContent_Declare(SDL3_ttf
		GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
		GIT_TAG release-3.2.2
		GIT_SHALLOW TRUE
	)

	# Le due librerie vengono compilate statiche, indipendentemente dal
	# resto del progetto.
	set(_chess_saved_build_shared "${BUILD_SHARED_LIBS}")
	set(BUILD_SHARED_LIBS OFF)
	FetchContent_MakeAvailable(SDL3 SDL3_ttf)
	set(BUILD_SHARED_LIBS "${_chess_saved_build_shared}")
	unset(_chess_saved_build_shared)

	# Con build statiche i target possono avere nomi con suffisso
	# -static, quindi si cerca quello disponibile.
	if(TARGET SDL3::SDL3)
		set(CHESS_SDL3_TARGET SDL3::SDL3)
	elseif(TARGET SDL3::SDL3-static)
		set(CHESS_SDL3_TARGET SDL3::SDL3-static)
	else()
		message(FATAL_ERROR "FetchContent: target SDL3::SDL3 non creato")
	endif()

	if(TARGET SDL3_ttf::SDL3_ttf)
		set(CHESS_SDL3_TTF_TARGET SDL3_ttf::SDL3_ttf)
	elseif(TARGET SDL3_ttf::SDL3_ttf-static)
		set(CHESS_SDL3_TTF_TARGET SDL3_ttf::SDL3_ttf-static)
	elseif(TARGET SDL3_ttf)
		set(CHESS_SDL3_TTF_TARGET SDL3_ttf)
	else()
		message(FATAL_ERROR "FetchContent: target SDL3_ttf non creato")
	endif()
endif()

target_link_libraries(chess PRIVATE
	${CHESS_SDL3_TARGET}
	${CHESS_SDL3_TTF_TARGET}
)
