package com.lizardodemianpineroalarcon.laboratorioeducativo

data class LiquidState(
    val substanceId: String,
    val color: Int,
    val amountMl: Float
)

class LiquidController {

    private val liquids = mutableListOf<LiquidState>()

    fun addLiquid(
        substanceId: String,
        color: Int,
        amountMl: Float
    ) {
        if (amountMl <= 0f) return

        val index = liquids.indexOfFirst {
            it.substanceId == substanceId
        }

        if (index >= 0) {
            val old = liquids[index]
            liquids[index] = old.copy(
                amountMl = old.amountMl + amountMl
            )
        } else {
            liquids.add(
                LiquidState(substanceId, color, amountMl)
            )
        }
    }

    fun getLiquids(): List<LiquidState> {
        return liquids.toList()
    }

    fun getTotalMl(): Float {
        return liquids.sumOf { it.amountMl.toDouble() }.toFloat()
    }

    fun clear() {
        liquids.clear()
    }
}
