cmake_minimum_required(VERSION 3.22.1)
project(pocketllm_jni)

set(LLAMA_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../../../third_party/llama.cpp")
set(LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../jniLibs/arm64-v8a")

include_directories(
    "${LLAMA_ROOT}/include"
    "${LLAMA_ROOT}/ggml/include"
)

add_library(ggml-base SHARED IMPORTED)
set_target_properties(ggml-base PROPERTIES
    IMPORTED_LOCATION "${LIB_DIR}/libggml-base.so")

add_library(ggml-cpu SHARED IMPORTED)
set_target_properties(ggml-cpu PROPERTIES
    IMPORTED_LOCATION "${LIB_DIR}/libggml-cpu.so")

add_library(ggml SHARED IMPORTED)
set_target_properties(ggml PROPERTIES
    IMPORTED_LOCATION "${LIB_DIR}/libggml.so")

add_library(llama SHARED IMPORTED)
set_target_properties(llama PROPERTIES
    IMPORTED_LOCATION "${LIB_DIR}/libllama.so")

add_library(pocketllm_jni SHARED native-lib.cpp)

find_library(log-lib log)

target_link_libraries(pocketllm_jni
    llama
    ggml
    ggml-cpu
    ggml-base
    ${log-lib}
)
