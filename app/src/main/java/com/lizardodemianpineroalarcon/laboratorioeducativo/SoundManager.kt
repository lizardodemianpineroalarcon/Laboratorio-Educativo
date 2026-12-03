package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.content.Context
import android.media.SoundPool

class SoundManager(context: Context) {

    private val soundPool = SoundPool.Builder()
        .setMaxStreams(8)
        .build()

    private val sounds = mutableMapOf<String, Int>()

    init {
        load(context, "liquid_pouring", R.raw.liquid_pouring)
        load(context, "glass_fill", R.raw.glass_fill)
        load(context, "bubble_pop", R.raw.bubble_pop)
        load(context, "powder_falling", R.raw.powder_falling)
        load(context, "energy_effect", R.raw.energy_effect)
    }

    private fun load(
        context: Context,
        name: String,
        resource: Int
    ) {
        sounds[name] = soundPool.load(context, resource, 1)
    }

    fun play(name: String, loop: Boolean = false) {
        val soundId = sounds[name] ?: return

        soundPool.play(
            soundId,
            1f,
            1f,
            1,
            if (loop) -1 else 0,
            1f
        )
    }

    fun stop(streamId: Int) {
        soundPool.stop(streamId)
    }

    fun release() {
        soundPool.release()
        sounds.clear()
    }
}
