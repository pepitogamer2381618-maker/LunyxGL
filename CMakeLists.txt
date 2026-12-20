cmake_minimum_required(VERSION 3.22)
project(LunyxGL VERSION 0.1.0 LANGUAGES CXX)

if(NOT ANDROID)
    message(FATAL_ERROR "LunyxGL currently targets Android NDK builds.")
endif()

add_library(LunyxGL SHARED
    src/Renderer.cpp
    src/Chunk.cpp
    src/World.cpp
    src/AndroidBridge.cpp
)

target_include_directories(LunyxGL PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(LunyxGL PUBLIC cxx_std_17)

find_library(GLESV3_LIBRARY GLESv3 REQUIRED)
find_library(ANDROID_LOG_LIBRARY log REQUIRED)
target_link_libraries(LunyxGL PRIVATE ${GLESV3_LIBRARY} ${ANDROID_LOG_LIBRARY})
target_compile_options(LunyxGL PRIVATE -Wall -Wextra -Wpedantic)
