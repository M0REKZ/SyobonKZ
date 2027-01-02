
cmake_minimum_required(VERSION 3.20)
project(SyobonKZ)

set(CMAKE_CXX_STANDARD 11)


# Set the name of the executable
if( ${CMAKE_SYSTEM_NAME} MATCHES "Android")
    set(EXECUTABLE_NAME main)
else()
    set(EXECUTABLE_NAME SyobonKZ)
endif()

if( ${CMAKE_SYSTEM_NAME} MATCHES "Android")
    set(BUILD_SHARED_LIBS ON)
else()
    set(BUILD_SHARED_LIBS OFF)
endif()


# import ExternalProject module
include(ExternalProject)

# set the output directory for built objects.
# this makes sure that the dynamic libraries goes into the build directory automatically.
set(SYOBONKZ_LIB_INSTALL_DIR ${CMAKE_BINARY_DIR}/local_libs)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${SYOBONKZ_LIB_INSTALL_DIR}")

# prevent installing to system directories. 
set(CMAKE_INSTALL_PREFIX "${CMAKE_BINARY_DIR}" CACHE INTERNAL "")


if( ${CMAKE_SYSTEM_NAME} MATCHES "Android")
    find_package(SDL3 REQUIRED)
    find_package(SDL3_image REQUIRED)
    find_package(SDL3_mixer REQUIRED)
    find_package(SDL3_ttf REQUIRED)

    # we will put SDL3::Headers in SDL3_INCLUDE_DIR to pass it into SDL3_gfx
    get_target_property(SDL3_INCLUDE_DIR SDL3::Headers INTERFACE_INCLUDE_DIRECTORIES)

    # add SDL3_gfx
    add_subdirectory(${PROJECT_SOURCE_DIR}/lib/SDL3_gfx EXCLUDE_FROM_ALL)

    # dont build static
    set_target_properties(SDL3_gfx_Static PROPERTIES EXCLUDE_FROM_ALL TRUE)
    set(SDL3_GFX_LIB SDL3_gfx_Shared)
else()
    # dont build sdl3 tests
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)

    # need ttf libs
    set(SDLTTF_VENDORED ON CACHE BOOL "" FORCE)

    # this gives error when building on windows, we dont need AVIF anyways...
    set(SDLIMAGE_AVIF OFF CACHE BOOL "" FORCE)

    # add SDL3 libs
    add_subdirectory(${PROJECT_SOURCE_DIR}/lib/SDL3 EXCLUDE_FROM_ALL)
    add_subdirectory(${PROJECT_SOURCE_DIR}/lib/SDL3_image EXCLUDE_FROM_ALL)
    add_subdirectory(${PROJECT_SOURCE_DIR}/lib/SDL3_mixer EXCLUDE_FROM_ALL)
    add_subdirectory(${PROJECT_SOURCE_DIR}/lib/SDL3_ttf EXCLUDE_FROM_ALL)

    # we will put SDL3::Headers in SDL3_INCLUDE_DIR to pass it into SDL3_gfx
    get_target_property(SDL3_INCLUDE_DIR SDL3::Headers INTERFACE_INCLUDE_DIRECTORIES)

    # add SDL3_gfx
    ### CMakeLists.txt included with this SDL3_gfx implementation requires a already installed SDL3
    ### But this project uses it as a submodule, causing it to throw a error while finding it
    ### So lets just build it as part of this project instead
    set(SDL3_GFX_DIR ${CMAKE_CURRENT_SOURCE_DIR}/lib/SDL3_gfx)

    file(GLOB SDL3_GFX_SOURCES CONFIGURE_DEPENDS
        ${SDL3_GFX_DIR}/*.c
        ${SDL3_GFX_DIR}/*.h
    )

    add_library(libSDL3_gfx STATIC ${SDL3_GFX_SOURCES})

    ### Tell SDL3_gfx where to find SDL3 headers
    target_include_directories(libSDL3_gfx
        PUBLIC
            ${SDL3_GFX_DIR}
            ${SDL3_INCLUDE_DIR}
    )

    set(SDL3_GFX_LIB libSDL3_gfx)
endif()



if(MINGW)
    set(SYOBONKZ_WINDOWS_ICON icon.ico)
    set(SYOBONKZ_WINDOWS_ICON_RC icon.rc)
    set(SYOBONKZ_WINDOWS_ICON_RC_FULL_PATH ${PROJECT_SOURCE_DIR}/${SYOBONKZ_WINDOWS_ICON})
    configure_file("icon.rc.in" "${SYOBONKZ_WINDOWS_ICON_RC}")
else()
    set(SYOBONKZ_WINDOWS_ICON_RC)
endif()

set(SOURCE_FILES_SYOBON
    main.h
    main.cpp
    loadg.cpp
    DxLib.h
    DxLib.cpp

    # files added by +KZ to split the code
    backgrounds.h
    backgrounds.cpp
    blocks.h
    blocks.cpp
    config.h
    config.cpp
    entities.h
    entities.cpp
    effects.h
    effects.cpp
    global_vars.h
    global_vars.cpp
    levels/kaizosa.cpp
    levels/levels.h
    levels/levels.cpp
    levels/sa1.cpp
    levels/sa2.cpp
    levels/sa3.cpp
    levels/sajam.cpp
    levels/skzcredits.cpp
    levels/skztrueaction.cpp
    lifts.h
    lifts.cpp
    objects.h
    objects.cpp
    pause.h
    pause.cpp
    player.h
    player.cpp
    title.h
    title.cpp

    # a thing filled with macros and preprocessor checks
    crossplatform.h
    crossplatform.cpp

    # for different sdl versions
    sdl_includer.h
    sdl_includer.cpp

    # windows icon
    ${SYOBONKZ_WINDOWS_ICON_RC}
)

if( ${CMAKE_SYSTEM_NAME} MATCHES "Android")
    add_library(${EXECUTABLE_NAME} SHARED ${SOURCE_FILES_SYOBON})
else()
    add_executable(${EXECUTABLE_NAME} ${SOURCE_FILES_SYOBON})
endif()

target_include_directories(${EXECUTABLE_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# make app bundle on macOS
if(APPLE)
    set_target_properties(${EXECUTABLE_NAME} PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_BUNDLE_NAME "SyobonKZ"
        MACOSX_BUNDLE_GUI_IDENTIFIER "io.github.m0rekz.SyobonKZ"
        MACOSX_BUNDLE_BUNDLE_VERSION "1.0.0"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
        MACOSX_BUNDLE_ICON_FILE icon.icns
    )
endif()

# we should not need to include standard libraries as .dll/.so
if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    target_link_options(${EXECUTABLE_NAME} PRIVATE -static-libgcc)
    target_link_options(${EXECUTABLE_NAME} PRIVATE -static-libstdc++)
elseif(MINGW)
    target_link_options(${EXECUTABLE_NAME} PRIVATE --static)
    target_link_options(${EXECUTABLE_NAME} PRIVATE -lpthread)
endif()

# html
if( ${CMAKE_SYSTEM_NAME} MATCHES "Emscripten")
    set(SYOBONKZ_EMSCRIPTEN_C_FLAGS "-lidbfs.js -s ASYNCIFY -s ASYNCIFY_IMPORTS=InitSaveFS -s INITIAL_MEMORY=256MB")
    set(SYOBONKZ_EMSCRIPTEN_LINK_FLAGS "--use-preload-plugins --preload-file text --preload-file res --preload-file BGM --preload-file SE -sSTACK_SIZE=32MB")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${SYOBONKZ_EMSCRIPTEN_C_FLAGS} ${SYOBONKZ_EMSCRIPTEN_LINK_FLAGS}")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${SYOBONKZ_EMSCRIPTEN_C_FLAGS} ${SYOBONKZ_EMSCRIPTEN_LINK_FLAGS}")
    set(CMAKE_EXECUTABLE_SUFFIX ".html")
    target_link_options(${EXECUTABLE_NAME} PRIVATE
        ${SYOBONKZ_EMSCRIPTEN_LINK_FLAGS}
    )
endif()

target_include_directories(${EXECUTABLE_NAME} PRIVATE
    SDL3::Headers
    SDL3_image::Headers
    SDL3_mixer::Headers
    SDL3_ttf::Headers
    SDL3_gfx::Headers
    ${CMAKE_BINARY_DIR}/include/
    ${PROJECT_SOURCE_DIR}/lib/
)

target_link_libraries(${EXECUTABLE_NAME} PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
    SDL3_mixer::SDL3_mixer
    SDL3_ttf::SDL3_ttf
    ${SDL3_GFX_LIB}
)

# copy syobon action data
if(NOT APPLE)
    add_custom_target(SYOBONKZ_DATA ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${PROJECT_SOURCE_DIR}/data/BGM/ ${CMAKE_BINARY_DIR}/BGM/
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${PROJECT_SOURCE_DIR}/data/res/ ${CMAKE_BINARY_DIR}/res/
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${PROJECT_SOURCE_DIR}/data/SE/ ${CMAKE_BINARY_DIR}/SE/
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${PROJECT_SOURCE_DIR}/data/text/ ${CMAKE_BINARY_DIR}/text/
    )
else()
    add_custom_target(SYOBONKZ_DATA ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${PROJECT_SOURCE_DIR}/data/BGM/ $<TARGET_BUNDLE_CONTENT_DIR:${EXECUTABLE_NAME}>/Resources/BGM/
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${PROJECT_SOURCE_DIR}/data/res/ $<TARGET_BUNDLE_CONTENT_DIR:${EXECUTABLE_NAME}>/Resources/res/
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${PROJECT_SOURCE_DIR}/data/SE/ $<TARGET_BUNDLE_CONTENT_DIR:${EXECUTABLE_NAME}>/Resources/SE/
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${PROJECT_SOURCE_DIR}/data/text/ $<TARGET_BUNDLE_CONTENT_DIR:${EXECUTABLE_NAME}>/Resources/text/

        # macOS icon
        COMMAND ${CMAKE_COMMAND} -E copy ${PROJECT_SOURCE_DIR}/icon.icns $<TARGET_BUNDLE_CONTENT_DIR:${EXECUTABLE_NAME}>/Resources/icon.icns
    )
endif()

add_dependencies(${EXECUTABLE_NAME} SYOBONKZ_DATA)
