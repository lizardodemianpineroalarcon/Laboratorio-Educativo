package com.lizardodemianpineroalarcon.laboratorioeducativo

class BottleController(
    private val bottleView: Bottle3DView
) {
    companion object {
        const val TEST_TUBE = 0
        const val ERLENMEYER = 1
        const val BEAKER = 2
    }

    fun selectBottle(type: Int) {
        if (type in TEST_TUBE..BEAKER) {
            bottleView.selectBottle(type)
        }
    }
}
