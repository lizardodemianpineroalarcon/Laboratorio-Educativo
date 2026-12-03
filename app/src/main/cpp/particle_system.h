#ifndef PARTICLE_SYSTEM_H
#define PARTICLE_SYSTEM_H

#include <vector>

struct Particle {
    float x;
    float y;
    float z;

    float velocityX;
    float velocityY;
    float velocityZ;

    float size;
};

class ParticleSystem {
public:
    void addParticle(
        float x,
        float y,
        float z,
        float size
    );

    void update(float deltaTime);

    void clear();

    const std::vector<Particle>& getParticles() const;

private:
    std::vector<Particle> particles;
};

#endif
