package com.lizardodemianpineroalarcon.laboratorioeducativo

class TemperatureController {

    var heatingEnabled: Boolean = false
        private set

    var temperatureCelsius: Float = 20f
        private set

    fun setHeating(enabled: Boolean) {
        heatingEnabled = enabled
    }

    fun updateSimulation(deltaSeconds: Float) {
        if (deltaSeconds <= 0f) return

        temperatureCelsius =
            if (heatingEnabled) {
                (temperatureCelsius + deltaSeconds * 2f)
                    .coerceAtMost(100f)
            } else {
                (temperatureCelsius - deltaSeconds * 0.5f)
                    .coerceAtLeast(20f)
            }
    }

    fun reset() {
        heatingEnabled = false
        temperatureCelsius = 20f
    }
}
