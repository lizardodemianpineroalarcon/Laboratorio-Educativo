package com.lizardodemianpineroalarcon.laboratorioeducativo

object BottleNative {

    init {
        System.loadLibrary("laboratorio")
    }

    // Inicialización y renderizado
    external fun nativeInit()
    external fun nativeResize(width: Int, height: Int)
    external fun nativeRender()

    // Movimiento y selección de recipientes
    external fun nativeRotate(dx: Float, dy: Float)
    external fun nativeSetBottle(type: Int)

    // Control de partículas
    external fun nativeSetParticleSize(size: Float)

    // Calentamiento simulado
    external fun nativeSetHeating(enabled: Boolean)

    // Añadir sustancias a la simulación
    external fun nativeAddSubstance(
        category: String,
        substance: String
    )

    // Retirar contenido progresivamente
    external fun nativeRemoveContent(amount: Float)
}
