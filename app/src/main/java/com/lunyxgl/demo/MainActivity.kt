package com.lunyxgl.demo

import android.app.Activity
import android.opengl.GLSurfaceView
import android.os.Bundle
import android.view.View
import javax.microedition.khronos.egl.EGLConfig
import javax.microedition.khronos.opengles.GL10

class MainActivity : Activity() {
    private lateinit var surface: GLSurfaceView

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        surface = GLSurfaceView(this).apply {
            setEGLContextClientVersion(3)
            preserveEGLContextOnPause = true
            setRenderer(DemoRenderer())
            renderMode = GLSurfaceView.RENDERMODE_CONTINUOUSLY
            systemUiVisibility = (
                View.SYSTEM_UI_FLAG_FULLSCREEN
                    or View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    or View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
            )
        }
        setContentView(surface)
    }

    override fun onResume() {
        super.onResume()
        if (::surface.isInitialized) surface.onResume()
    }

    override fun onPause() {
        if (::surface.isInitialized) surface.onPause()
        super.onPause()
    }

    private class DemoRenderer : GLSurfaceView.Renderer {
        private val nativeRenderer = NativeRenderer()

        override fun onSurfaceCreated(gl: GL10?, config: EGLConfig?) {
            nativeRenderer.nativeClear(0.035f, 0.055f, 0.10f, 1.0f)
        }

        override fun onSurfaceChanged(gl: GL10?, width: Int, height: Int) {
            android.opengl.GLES20.glViewport(0, 0, width, height)
        }

        override fun onDrawFrame(gl: GL10?) {
            nativeRenderer.nativeClear(0.035f, 0.055f, 0.10f, 1.0f)
        }
    }
}
