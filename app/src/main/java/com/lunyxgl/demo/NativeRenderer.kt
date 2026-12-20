package com.lunyxgl.demo

class NativeRenderer {
    external fun nativeClear(red: Float, green: Float, blue: Float, alpha: Float)

    companion object {
        init {
            System.loadLibrary("LunyxGL")
        }
    }
}
