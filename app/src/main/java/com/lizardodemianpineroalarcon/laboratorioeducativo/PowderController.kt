package com.lizardodemianpineroalarcon.laboratorioeducativo

data class PowderState(
    val substanceId: String,
    val color: Int,
    val amountGrams: Float
)

class PowderController {

    private val powders = mutableListOf<PowderState>()

    fun addPowder(
        substanceId: String,
        color: Int,
        amountGrams: Float
    ) {
        if (amountGrams <= 0f) return

        val index = powders.indexOfFirst {
            it.substanceId == substanceId
        }

        if (index >= 0) {
            val old = powders[index]
            powders[index] = old.copy(
                amountGrams = old.amountGrams + amountGrams
            )
        } else {
            powders.add(
                PowderState(substanceId, color, amountGrams)
            )
        }
    }

    fun getPowders(): List<PowderState> {
        return powders.toList()
    }

    fun clear() {
        powders.clear()
    }
}
