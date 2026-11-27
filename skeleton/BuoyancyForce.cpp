#include "BuoyancyForce.h"

BuoyancyForce::BuoyancyForce(float liquidDensity, float surfaceY, float k1, float planeSize)
    : liquidDensity(liquidDensity), surfaceY(surfaceY), k1(k1),
    planeTransform(0.0f, surfaceY, 0.0f)
{
    // Superficie del agua: un cubo con una Y muy pequeña
    const float half = planeSize * 0.5f;
    physx::PxShape* shape = CreateShape(physx::PxBoxGeometry(half, 0.05f, half));
    plane = new RenderItem(shape, &planeTransform, Vector4(0.0f, 0.4f, 1.0f, 1.0f));
}

BuoyancyForce::~BuoyancyForce()
{
    if (plane) plane->release();
}

float BuoyancyForce::getImmersed(float h, float height) const
{
    if (h - surfaceY > height * 0.5f) {
        return 0.0f;                                   // Completamente fuera
    }
    else if (surfaceY - h > height * 0.5f) {
        return 1.0f;                                   // Completamente sumergido
    }
    return (surfaceY - h) / height + 0.5f;             // Sumergido en parte
}

void BuoyancyForce::updateForce(Particle* particle, double dt)
{
    if (particle == nullptr) return;

    // El objeto es un cubo: altura = lado, volumen = lado^3
    const float height = particle->getSize();
    const float volume = height * height * height;

    const float immersed = getImmersed(particle->getPosition().y, height);
    if (immersed <= 0.0f) return;

    // Empuje: E = densidad * V * fracción sumergida * g (hacia arriba)
    Vector3 force(0.0f, liquidDensity * volume * immersed * 9.81f, 0.0f);

    // Rozamiento con el líquido, proporcional a la parte sumergida
    force += particle->getVelocity() * (-k1 * immersed);

    particle->applyForce(force);
}
