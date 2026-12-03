package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.view.MotionEvent
import android.view.View

class FunnelController(
    private val target: View,
    private val onStartPouring: () -> Unit,
    private val onStopPouring: () -> Unit
) {

    private val holdDuration = 1000L

    private var pouring = false

    private val startAction = Runnable {
        pouring = true
        onStartPouring()
    }

    init {
        target.setOnTouchListener { _, event ->

            when (event.action) {

                MotionEvent.ACTION_DOWN -> {
                    pouring = false
                    target.removeCallbacks(startAction)
                    target.postDelayed(
                        startAction,
                        holdDuration
                    )
                    true
                }

                MotionEvent.ACTION_UP,
                MotionEvent.ACTION_CANCEL -> {

                    target.removeCallbacks(startAction)

                    if (pouring) {
                        pouring = false
                        onStopPouring()
                    }

                    true
                }

                else -> true
            }
        }
    }

    fun stop() {
        target.removeCallbacks(startAction)

        if (pouring) {
            pouring = false
            onStopPouring()
        }
    }
}
