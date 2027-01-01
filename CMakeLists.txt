cmake_minimum_required(VERSION 3.15)
project(HitmanCounter LANGUAGES CXX)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

if(NOT TARGET ZHMModSDK)
    if(NOT DEFINED ZHMMODSDK_DEV_PKG)
        message(FATAL_ERROR
            "Set ZHMMODSDK_DEV_PKG to an extracted ZHM Mod SDK DevPkg, or add HitmanCounter to the SDK MODS list. "
            "See README.md for build instructions."
        )
    endif()
    if(NOT DEFINED DIRECTX_HEADERS_INCLUDE_DIR)
        message(FATAL_ERROR "Set DIRECTX_HEADERS_INCLUDE_DIR to the include directory from DirectX-Headers.")
    endif()

    set(ZHMMODSDK_DIST_DIR "${ZHMMODSDK_DEV_PKG}/release")
    set(ZHMMODSDK_INCLUDE_DIR "${ZHMMODSDK_DEV_PKG}/include")
    include("${ZHMMODSDK_DEV_PKG}/CMakeLists.txt")
endif()

add_library(HitmanCounter SHARED
    "The hitman counter mod.cpp"
    "The hitman counter mod.h"
)

target_compile_features(HitmanCounter PRIVATE cxx_std_23)
target_compile_definitions(HitmanCounter PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(HitmanCounter PRIVATE ZHMModSDK user32)
if(DEFINED ZHMMODSDK_DEV_PKG)
    target_link_libraries(HitmanCounter PRIVATE implot)
endif()
if(DEFINED DIRECTX_HEADERS_INCLUDE_DIR)
    target_include_directories(HitmanCounter PRIVATE "${DIRECTX_HEADERS_INCLUDE_DIR}")
endif()
set_target_properties(HitmanCounter PROPERTIES PREFIX "" OUTPUT_NAME "HitmanCounter")

if(MSVC)
    target_compile_options(HitmanCounter PRIVATE /utf-8)
endif()