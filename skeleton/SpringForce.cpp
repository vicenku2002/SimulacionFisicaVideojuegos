#include "SpringForce.h"

SpringForce::SpringForce(float k, float restLength, Particle* other, float b)
    : k(k), restLength(restLength), other(other), b(b)
{
}

Vector3 SpringForce::getOtherEnd() const
{
    return other->getPosition();
}

Vector3 SpringForce::getOtherVelocity() const
{
    return other->getVelocity();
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

    // Fuerza elástica
    Vector3 force = computeForce(d);

    // Amortiguamiento: se opone a la velocidad relativa en la dirección del muelle
    const float length = d.magnitude();
    if (b > 0.0f && length > 0.0001f && isTense(d)) {
        const Vector3 u = d / length;                                       // Dirección del muelle
        const Vector3 vRel = particle->getVelocity() - getOtherVelocity();  // Velocidad relativa
        force -= u * (b * vRel.dot(u));
    }

    particle->applyForce(force);
}