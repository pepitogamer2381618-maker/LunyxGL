# LunyxGL

LunyxGL is a small C++ graphics-library project targeting Android with OpenGL ES 3.2.

## Status

Early starter version. This is **not** a replacement implementation of OpenGL; it is a lightweight layer that uses the OpenGL ES driver supplied by the device.

## Requirements

- Android NDK with CMake support
- A device/GPU supporting OpenGL ES 3.2
- An application-provided current EGL/OpenGL ES context before calling rendering functions

## Build for Android

From the project root, using an installed Android NDK:

```sh
cmake -S . -B build-android \
  -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a \
  -DANDROID_PLATFORM=android-24
cmake --build build-android
```

The output is a native shared library. It is not a standalone APK.

## Example

After the app creates and makes an OpenGL ES context current:

```cpp
#include <LunyxGL/Renderer.hpp>

LunyxGL::Renderer renderer;
renderer.clear(0.05f, 0.08f, 0.15f, 1.0f);
```

## Performance

890 FPS is a target for experiments, not a guarantee. Actual frame rate depends on the GPU, CPU, thermal limits, display refresh rate, driver, and the work being rendered. Measure with GPU/CPU profiling rather than assuming a fixed FPS.
