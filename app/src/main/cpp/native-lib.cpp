#include <jni.h>
#include "llama.h"

extern "C"
JNIEXPORT jstring JNICALL
Java_com_pocketllm_app_NativeBridge_status(
    JNIEnv* env,
    jobject /* this */
) {
    llama_backend_init();

    const char* info = llama_print_system_info();

    return env->NewStringUTF(
        info ? info : "llama.cpp engine loaded"
    );
}
