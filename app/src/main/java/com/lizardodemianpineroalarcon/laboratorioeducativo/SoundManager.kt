
package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.content.Context
import android.media.AudioAttributes
import android.media.SoundPool

class SoundManager(context: Context) {

    private val appContext = context.applicationContext

    private val soundPool: SoundPool

    private val sampleIds = mutableMapOf<String, Int>()
    private val loadedSamples = mutableSetOf<String>()
    private val activeLoops = mutableMapOf<String, Int>()

    private val soundNames = listOf(
        "liquid_pouring",
        "glass_fill",
        "bubble_pop",
        "powder_falling",
        "energy_effect"
    )

    init {
        val attributes = AudioAttributes.Builder()
            .setUsage(AudioAttributes.USAGE_GAME)
            .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION)
            .build()

        soundPool = SoundPool.Builder()
            .setMaxStreams(6)
            .setAudioAttributes(attributes)
            .build()

        soundPool.setOnLoadCompleteListener { _, sampleId, status ->
            if (status == 0) {
                val name = sampleIds.entries
                    .firstOrNull { it.value == sampleId }
                    ?.key

                if (name != null) {
                    loadedSamples.add(name)
                }
            }
        }

        soundNames.forEach { name ->
            val resourceId = appContext.resources.getIdentifier(
                name,
                "raw",
                appContext.packageName
            )

            if (resourceId != 0) {
                sampleIds[name] = soundPool.load(
                    appContext,
                    resourceId,
                    1
                )
            }
        }
    }

    // Reproduce un sonido una sola vez.
    fun play(name: String) {
        val id = sampleIds[name] ?: return
        if (name !in loadedSamples) return

        soundPool.play(id, 1f, 1f, 1, 0, 1f)
    }

    // Reproduce continuamente mientras se mantenga activo.
    fun startLoop(name: String) {
        if (name in activeLoops) return
        if (name !in loadedSamples) return

        val id = sampleIds[name] ?: return

        val streamId = soundPool.play(
            id, 1f, 1f, 1, -1, 1f
        )

        if (streamId != 0) {
            activeLoops[name] = streamId
        }
    }

    // Detiene únicamente el sonido indicado.
    fun stopLoop(name: String) {
        val streamId = activeLoops.remove(name) ?: return
        soundPool.stop(streamId)
    }

    fun startLiquidSound() {
        startLoop("liquid_pouring")
    }

    fun stopLiquidSound() {
        stopLoop("liquid_pouring")
    }

    fun release() {
        activeLoops.values.forEach { streamId ->
            soundPool.stop(streamId)
        }

        activeLoops.clear()
        soundPool.release()
    }
}
