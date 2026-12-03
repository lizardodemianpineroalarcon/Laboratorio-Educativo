package com.lizardodemianpineroalarcon.laboratorioeducativo

object BottleNative {

    init {
        System.loadLibrary("laboratorio")
    }

    external fun nativeInit()
    external fun nativeResize(width: Int, height: Int)
    external fun nativeRender()
    external fun nativeRotate(dx: Float, dy: Float)
    external fun nativeSetBottle(type: Int)
}
