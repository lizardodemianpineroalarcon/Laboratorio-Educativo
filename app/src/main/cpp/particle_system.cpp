#include "particle_system.h"

#include <algorithm>

void ParticleSystem::addParticle(
    float x,
    float y,
    float z,
    float size
) {
    Particle particle{
        x, y, z,
        0.0f, 0.15f, 0.0f,
        std::max(0.01f, size)
    };

    particles.push_back(particle);
}

void ParticleSystem::update(float deltaTime) {
    deltaTime = std::max(
        0.0f,
        std::min(0.05f, deltaTime)
    );

    for (Particle& particle : particles) {
        particle.x += particle.velocityX * deltaTime;
        particle.y += particle.velocityY * deltaTime;
        particle.z += particle.velocityZ * deltaTime;
    }
}

void ParticleSystem::clear() {
    particles.clear();
}

const std::vector<Particle>&
ParticleSystem::getParticles() const {
    return particles;
}
