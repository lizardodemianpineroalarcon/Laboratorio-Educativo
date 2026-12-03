package com.lizardodemianpineroalarcon.laboratorioeducativo

import kotlin.random.Random

data class SimulatedParticle(
    var x: Float,
    var y: Float,
    var z: Float,
    var size: Float
)

class ParticleSystem {

    private val particles = mutableListOf<SimulatedParticle>()

    fun createParticles(count: Int) {
        repeat(count.coerceIn(0, 500)) {
            particles.add(
                SimulatedParticle(
                    x = Random.nextFloat() * 2f - 1f,
                    y = Random.nextFloat() * 2f - 1f,
                    z = Random.nextFloat() * 2f - 1f,
                    size = 0.02f + Random.nextFloat() * 0.04f
                )
            )
        }
    }

    fun getParticles(): List<SimulatedParticle> {
        return particles.toList()
    }

    fun clear() {
        particles.clear()
    }
}
