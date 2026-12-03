package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.os.Handler
import android.os.Looper
import android.view.MotionEvent
import android.view.View

class FunnelController(
    private val soundManager: SoundManager,
    private val onStartPouring: () -> Unit,
    private val onStopPouring: () -> Unit
) : View.OnTouchListener {

    private val handler = Handler(Looper.getMainLooper())

    private var isHolding = false
    private var isPouring = false

    private val startPouringTask = Runnable {
        if (isHolding) {
            isPouring = true
            soundManager.startLiquidSound()
            onStartPouring()
        }
    }

    override fun onTouch(view: View, event: MotionEvent): Boolean {
        when (event.action) {

            MotionEvent.ACTION_DOWN -> {
                isHolding = true
                handler.postDelayed(startPouringTask, 1000L)
                return true
            }

            MotionEvent.ACTION_UP,
            MotionEvent.ACTION_CANCEL -> {
                isHolding = false
                handler.removeCallbacks(startPouringTask)

                if (isPouring) {
                    isPouring = false
                    soundManager.stopLiquidSound()
                    onStopPouring()
                }

                return true
            }
        }

        return true
    }

    fun stop() {
        isHolding = false
        handler.removeCallbacks(startPouringTask)

        if (isPouring) {
            isPouring = false
            soundManager.stopLiquidSound()
            onStopPouring()
        }
    }
}
