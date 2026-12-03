package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.content.Context
import android.media.AudioAttributes
import android.media.SoundPool

class SoundManager(context: Context) {

    private val soundPool: SoundPool

    private var liquidSoundId = 0
    private var liquidStreamId = 0
    private var liquidLoaded = false

    init {
        val audioAttributes = AudioAttributes.Builder()
            .setUsage(AudioAttributes.USAGE_GAME)
            .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION)
            .build()

        soundPool = SoundPool.Builder()
            .setMaxStreams(4)
            .setAudioAttributes(audioAttributes)
            .build()

        liquidSoundId = soundPool.load(
            context.applicationContext,
            R.raw.liquid_pouring,
            1
        )

        soundPool.setOnLoadCompleteListener { _, sampleId, status ->
            if (sampleId == liquidSoundId && status == 0) {
                liquidLoaded = true
            }
        }
    }

    // Comienza el sonido continuo del líquido.
    fun startLiquidSound() {
        if (!liquidLoaded) return
        if (liquidStreamId != 0) return

        liquidStreamId = soundPool.play(
            liquidSoundId,
            1f,
            1f,
            1,
            -1,
            1f
        )
    }

    // Corta inmediatamente el sonido al soltar el embudo.
    fun stopLiquidSound() {
        if (liquidStreamId != 0) {
            soundPool.stop(liquidStreamId)
            liquidStreamId = 0
        }
    }

    fun release() {
        stopLiquidSound()
        soundPool.release()
    }
}
