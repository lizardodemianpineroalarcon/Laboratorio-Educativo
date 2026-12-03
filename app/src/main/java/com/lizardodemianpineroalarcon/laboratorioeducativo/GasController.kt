package com.lizardodemianpineroalarcon.laboratorioeducativo

data class GasState(
    val substanceId: String,
    val particleCount: Int
)

class GasController {

    private val gases = mutableListOf<GasState>()

    fun addGas(
        substanceId: String,
        particles: Int
    ) {
        if (particles <= 0) return

        val index = gases.indexOfFirst {
            it.substanceId == substanceId
        }

        if (index >= 0) {
            val old = gases[index]
            gases[index] = old.copy(
                particleCount = old.particleCount + particles
            )
        } else {
            gases.add(GasState(substanceId, particles))
        }
    }

    fun getGases(): List<GasState> {
        return gases.toList()
    }

    fun clear() {
        gases.clear()
    }
}
