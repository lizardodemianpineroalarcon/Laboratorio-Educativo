package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.widget.SeekBar

class AtomSizeController(
    private val slider: SeekBar,
    private val onSizeChanged: (Float) -> Unit
) {

    init {
        slider.max = 100
        slider.progress = 0

        slider.setOnSeekBarChangeListener(
            object : SeekBar.OnSeekBarChangeListener {

                override fun onProgressChanged(
                    seekBar: SeekBar?,
                    progress: Int,
                    fromUser: Boolean
                ) {
                    val size = 0.1f + (progress / 100f) * 1.9f
                    onSizeChanged(size)
                }

                override fun onStartTrackingTouch(
                    seekBar: SeekBar?
                ) {}

                override fun onStopTrackingTouch(
                    seekBar: SeekBar?
                ) {}
            }
        )
    }
}
