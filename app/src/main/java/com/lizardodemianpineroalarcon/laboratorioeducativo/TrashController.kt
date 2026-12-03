package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.os.Handler
import android.os.Looper

class TrashController(
    private val onRemoveAmount: (Float) -> Unit
) {
    private val handler = Handler(Looper.getMainLooper())

    private var isHolding = false

    private val smallAmount = 0.02f
    private val continuousAmount = 0.015f

    private val removeTask = object : Runnable {
        override fun run() {
            if (!isHolding) return

            onRemoveAmount(continuousAmount)

            handler.postDelayed(this, 100L)
        }
    }

    fun tap() {
        onRemoveAmount(smallAmount)
    }

    fun startHolding() {
        if (isHolding) return

        isHolding = true

        handler.postDelayed(removeTask, 350L)
    }

    fun stopHolding() {
        isHolding = false
        handler.removeCallbacks(removeTask)
    }

    fun destroy() {
        stopHolding()
    }
}
