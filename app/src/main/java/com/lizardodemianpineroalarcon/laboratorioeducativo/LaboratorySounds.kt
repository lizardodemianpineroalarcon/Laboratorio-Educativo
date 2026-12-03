package com.lizardodemianpineroalarcon.laboratorioeducativo

class LaboratorySounds(
    private val soundManager: SoundManager
) {
    fun liquidStarted() {
        soundManager.play("liquid_pouring")
    }

    fun bottleFilled() {
        soundManager.play("glass_fill")
    }

    fun bubblesProduced() {
        soundManager.play("bubble_pop")
    }

    fun powderAdded() {
        soundManager.play("powder_falling")
    }

    fun energeticReaction() {
        soundManager.play("energy_effect")
    }

    // Los gases no producen sonido.
}
