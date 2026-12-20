#include <jni.h>
#include <LunyxGL/Renderer.hpp>

extern "C" JNIEXPORT void JNICALL
Java_com_lunyxgl_demo_NativeRenderer_nativeClear(
    JNIEnv*, jobject, jfloat red, jfloat green, jfloat blue, jfloat alpha
) {
    LunyxGL::Renderer renderer;
    renderer.clear(red, green, blue, alpha);
}

extern "C" JNIEXPORT void JNICALL
Java_com_lunyxgl_demo_NativeRenderer_nativeDrawWorld(
    JNIEnv*, jobject, jfloat angleRadians, jfloat aspectRatio
) {
    LunyxGL::Renderer renderer;
    renderer.drawWorld(angleRadians, aspectRatio);
}
