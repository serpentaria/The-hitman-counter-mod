cmake_minimum_required(VERSION 3.15)
project(HitmanCounter LANGUAGES CXX)

if(NOT TARGET ZHMModSDK)
    message(FATAL_ERROR
        "HitmanCounter is a ZHM Mod SDK plugin. Copy this folder to ZHMModSDK/Mods/HitmanCounter, "
        "add HitmanCounter to the SDK root MODS list, then configure and build from the SDK root. "
        "See README.md for the full steps."
    )
endif()

add_library(HitmanCounter SHARED
    "The hitman counter mod.cpp"
    "The hitman counter mod.h"
)

target_compile_features(HitmanCounter PRIVATE cxx_std_23)
target_link_libraries(HitmanCounter PRIVATE ZHMModSDK user32)
set_target_properties(HitmanCounter PROPERTIES PREFIX "" OUTPUT_NAME "HitmanCounter")

if(MSVC)
    target_compile_options(HitmanCounter PRIVATE /utf-8)
endif()