package com.pocketllm.app

object NativeBridge {
    init {
        System.loadLibrary("pocketllm_jni")
    }

    external fun status(): String
}
