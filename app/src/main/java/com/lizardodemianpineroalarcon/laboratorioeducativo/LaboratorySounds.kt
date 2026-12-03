package com.lizardodemianpineroalarcon.laboratorioeducativo

class LaboratorySounds(
    private val soundManager: SoundManager
) {

    // Líquido: sonido continuo.
    fun liquidStarted() {
        soundManager.startLiquidSound()
    }

    fun liquidStopped() {
        soundManager.stopLiquidSound()
    }

    // Resonancia opcional del recipiente.
    fun bottleFilled() {
        soundManager.play("glass_fill")
    }

    // Burbujas: sonido continuo mientras se producen.
    fun bubblesProduced() {
        soundManager.startLoop("bubble_pop")
    }

    fun bubblesStopped() {
        soundManager.stopLoop("bubble_pop")
    }

    // Polvo: sonido continuo mientras cae.
    fun powderAdded() {
        soundManager.startLoop("powder_falling")
    }

    fun powderStopped() {
        soundManager.stopLoop("powder_falling")
    }

    // Efecto energético: se reproduce una vez y no se corta
    // al detener los sonidos continuos.
    fun energeticReaction() {
        soundManager.play("energy_effect")
    }

    // Los gases no producen sonido.
}
