
package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.app.Activity
import android.app.ActivityManager
import android.content.Context
import android.opengl.GLSurfaceView
import android.os.Bundle
import android.widget.FrameLayout
import android.widget.TextView
import android.graphics.Color
import android.opengl.GLES20
import android.opengl.GLES30
import android.view.View

class MainActivity : Activity() {

    private lateinit var glView: GLSurfaceView
    private lateinit var glContainer: FrameLayout
    private lateinit var labStatus: TextView

    private var supportsES3 = false

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        setContentView(R.layout.activity_main)

        glContainer = findViewById(R.id.glContainer)
        labStatus = findViewById(R.id.labStatus)

        checkOpenGLSupport()
        initializeOpenGL()
    }

    private fun checkOpenGLSupport() {
        val manager = getSystemService(
            Context.ACTIVITY_SERVICE
        ) as ActivityManager

        val info = manager.deviceConfigurationInfo

        supportsES3 = info.reqGlEsVersion >= 0x30000

        labStatus.text = if (supportsES3) {
            "Motor gráfico: OpenGL ES 3.0"
        } else {
            "Motor gráfico: OpenGL ES 2.0"
        }
    }

    private fun initializeOpenGL() {

        glView = GLSurfaceView(this).apply {

            setEGLContextClientVersion(
                if (supportsES3) 3 else 2
            )

            setRenderer(LaboratoryRenderer())

            renderMode =
                GLSurfaceView.RENDERMODE_CONTINUOUSLY

        }

        glContainer.addView(
            glView,
            FrameLayout.LayoutParams(
                FrameLayout.LayoutParams.MATCH_PARENT,
                FrameLayout.LayoutParams.MATCH_PARENT
            )
        )
    }

    override fun onPause() {
        super.onPause()

        if (::glView.isInitialized) {
            glView.onPause()
        }
    }

    override fun onResume() {
        super.onResume()

        if (::glView.isInitialized) {
            glView.onResume()
        }
    }
}

class LaboratoryRenderer : GLSurfaceView.Renderer {

    override fun onSurfaceCreated(
        gl: javax.microedition.khronos.opengles.GL10?,
        config: javax.microedition.khronos.egl.EGLConfig?
    ) {

        GLES20.glClearColor(
            0.04f,
            0.06f,
            0.14f,
            1f
        )
    }

    override fun onSurfaceChanged(
        gl: javax.microedition.khronos.opengles.GL10?,
        width: Int,
        height: Int
    ) {

        GLES20.glViewport(
            0,
            0,
            width,
            height
        )
    }

    override fun onDrawFrame(
        gl: javax.microedition.khronos.opengles.GL10?
    ) {

        GLES20.glClear(
            GLES20.GL_COLOR_BUFFER_BIT or
            GLES20.GL_DEPTH_BUFFER_BIT
        )
    }
}
