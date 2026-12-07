cmake_minimum_required(VERSION 3.22)

project(NeoNativeMods LANGUAGES C CXX)

if(NOT ANDROID)
    message(FATAL_ERROR "Android NDK required")
endif()

add_library(NeoNativeMods SHARED
    runtime/Registry.cpp
    android/NativeBridge.cpp
)

target_compile_features(NeoNativeMods
    PRIVATE cxx_std_23
)

target_include_directories(NeoNativeMods
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_definitions(NeoNativeMods
    PRIVATE
        NEO_NATIVE_ANDROID=1
)

target_link_libraries(NeoNativeMods
    PRIVATE
        android
        log
)

set_target_properties(NeoNativeMods PROPERTIES
    OUTPUT_NAME "NeoNativeMods"
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN YES
    LIBRARY_OUTPUT_DIRECTORY
        "${NEONATIVE_JNILIBS_DIR}/${ANDROID_ABI}"
)
