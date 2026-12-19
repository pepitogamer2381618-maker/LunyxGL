# LunyxGL on Android

## Minecraft Bedrock limitation
A normal Bedrock .mcaddon cannot load or replace Minecraft's native renderer. Bedrock uses RenderDragon, so this repository does not inject LunyxGL into the official Minecraft app.

## Current route
1. Build LunyxGL as an Android native shared library with the Android NDK.
2. Create a separate Android test app that owns an EGL/OpenGL ES context.
3. Load libLunyxGL.so from that app using Android NDK/JNI.
4. Call LunyxGL rendering methods only while the OpenGL ES context is current.

The current library is an early foundation: it clears the screen and contains CPU-side voxel chunk data. It does not yet draw textured 3D blocks or provide a complete Minecraft-like game.
