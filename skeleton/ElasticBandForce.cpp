#include "ElasticBandForce.h"

ElasticBandForce::ElasticBandForce(float k, float restLength, Particle* other)
    : SpringForce(k, restLength, other)
{
}

Vector3 ElasticBandForce::computeForce(const Vector3& d) const
{
    //goma encogida o en reposo: no hay fuerza
    if (d.magnitude() <= restLength) return Vector3(0.0f, 0.0f, 0.0f);

    //goma estirada: misma fuerza que un muelle
    return SpringForce::computeForce(d);
}
