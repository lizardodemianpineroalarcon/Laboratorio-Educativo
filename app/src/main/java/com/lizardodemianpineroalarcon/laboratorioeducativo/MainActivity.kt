
package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.app.Activity
import android.app.ActivityManager
import android.content.Context
import android.opengl.GLSurfaceView
import android.os.Bundle
import android.widget.TextView
import android.widget.LinearLayout
import android.view.Gravity
import android.graphics.Color

class MainActivity : Activity() {

    private lateinit var glView: GLSurfaceView

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        val manager = getSystemService(
            Context.ACTIVITY_SERVICE
        ) as ActivityManager

        val info = manager.deviceConfigurationInfo
        val supportsES3 = info.reqGlEsVersion >= 0x30000

        val layout = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setBackgroundColor(Color.rgb(10, 15, 35))
        }

        val title = TextView(this).apply {
            text = "🧪 Laboratorio Educativo"
            textSize = 25f
            setTextColor(Color.WHITE)
            gravity = Gravity.CENTER
            setPadding(12, 30, 12, 20)
        }

        val subtitle = TextView(this).apply {
            text = "Preparando laboratorio 3D..."
            textSize = 15f
            setTextColor(Color.LTGRAY)
            gravity = Gravity.CENTER
        }

        glView = GLSurfaceView(this).apply {
            setEGLContextClientVersion(
                if (supportsES3) 3 else 2
            )
            setRenderer(LabRenderer())
            renderMode = GLSurfaceView.RENDERMODE_CONTINUOUSLY
        }

        layout.addView(title)
        layout.addView(subtitle)
        layout.addView(
            glView,
            LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                0,
                1f
            )
        )

        subtitle.text =
            "OpenGL ES ${if (supportsES3) "3.0" else "2.0"}"

        setContentView(layout)
    }

    override fun onPause() {
        super.onPause()
        glView.onPause()
    }

    override fun onResume() {
        super.onResume()
        glView.onResume()
    }
}

class LabRenderer : GLSurfaceView.Renderer {

    override fun onSurfaceCreated(
        gl: javax.microedition.khronos.opengles.GL10?,
        config: javax.microedition.khronos.egl.EGLConfig?
    ) {
        android.opengl.GLES20.glClearColor(
            0.04f, 0.07f, 0.16f, 1f
        )
    }

    override fun onSurfaceChanged(
        gl: javax.microedition.khronos.opengles.GL10?,
        width: Int,
        height: Int
    ) {
        android.opengl.GLES20.glViewport(
            0, 0, width, height
        )
    }

    override fun onDrawFrame(
        gl: javax.microedition.khronos.opengles.GL10?
    ) {
        android.opengl.GLES20.glClear(
            android.opengl.GLES20.GL_COLOR_BUFFER_BIT
        )
    }
}
