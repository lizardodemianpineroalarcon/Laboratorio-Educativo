package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.content.Context
import android.opengl.GLSurfaceView
import android.view.MotionEvent
import kotlin.math.abs

class Bottle3DView(context: Context) : GLSurfaceView(context) {

    private var previousX = 0f
    private var previousY = 0f

    init {
        setEGLContextClientVersion(2)
        setRenderer(object : Renderer {

            override fun onSurfaceCreated(
                gl: javax.microedition.khronos.opengles.GL10?,
                config: javax.microedition.khronos.egl.EGLConfig?
            ) {
                BottleNative.nativeInit()
            }

            override fun onSurfaceChanged(
                gl: javax.microedition.khronos.opengles.GL10?,
                width: Int,
                height: Int
            ) {
                BottleNative.nativeResize(width, height)
            }

            override fun onDrawFrame(
                gl: javax.microedition.khronos.opengles.GL10?
            ) {
                BottleNative.nativeRender()
            }
        })

        renderMode = RENDERMODE_CONTINUOUSLY
    }

    fun selectBottle(type: Int) {
        queueEvent {
            BottleNative.nativeSetBottle(type)
        }
    }

    override fun onTouchEvent(event: MotionEvent): Boolean {
        when (event.action) {
            MotionEvent.ACTION_DOWN -> {
                previousX = event.x
                previousY = event.y
                return true
            }

            MotionEvent.ACTION_MOVE -> {
                val dx = event.x - previousX
                val dy = event.y - previousY

                previousX = event.x
                previousY = event.y

                queueEvent {
                    BottleNative.nativeRotate(dx, dy)
                }

                return true
            }
        }

        return true
    }
}
