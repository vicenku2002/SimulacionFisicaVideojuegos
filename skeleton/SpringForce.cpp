#include "SpringForce.h"

SpringForce::SpringForce(float k, float restLength, Particle* other)
    : k(k), restLength(restLength), other(other)
{
}

Vector3 SpringForce::getOtherEnd() const
{
    return other->getPosition();
}

Vector3 SpringForce::computeForce(const Vector3& d) const
{
    const float length = d.magnitude();

    // Extremos en el mismo punto: no hay dirección definida
    if (length < 0.0001f) return Vector3(0.0f, 0.0f, 0.0f);

    // Deformación del muelle: positiva si está estirado, negativa si está comprimido
    const float deformation = length - restLength;

    // F = k * deformación * dirección unitaria (d / |d|)
    return d * (k * deformation / length);
}

void SpringForce::updateForce(Particle* particle, double dt)
{
    if (particle == nullptr) return;

    // Vector desde la partícula hasta el otro extremo del muelle
    const Vector3 d = getOtherEnd() - particle->getPosition();

    particle->applyForce(computeForce(d));
}