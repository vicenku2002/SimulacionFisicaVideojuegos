#pragma once
#pragma once

#include "SpringForce.h"

// Goma elástica: como un muelle, pero sólo actúa cuando está estirada.
// Si está encogida no ejerce fuerza
// .
class ElasticBandForce : public SpringForce
{
public:
    ElasticBandForce(float k, float restLength, Particle* other);

protected:
    Vector3 computeForce(const Vector3& d) const override;

    // La goma sólo está en tensión cuando está estirada
    bool isTense(const Vector3& d) const override { return d.magnitude() > restLength; }
};


