#pragma once

#include "WindForce.h"

// Torbellino
// v = K * ( -(z - zc), 50 - (y - yc), x - xc )
// Actúa dentro de un cilindro vertical de radio 'radius' y altura 'height' desde el centro.
class WhirlwindForce : public WindForce
{
public:
    WhirlwindForce(Vector3 center, float K, float radius, float height, float k1 = 1.0f, float k2 = 0.0f);

    void setK(float newK) { K = newK; }
    float getK() const { return K; }

protected:
    Vector3 getWindVelocity(const Vector3& pos) const override;
    bool isInside(const Vector3& pos) const override;

    float K;        // Intensidad del torbellino
    float radius;   // Radio de acción (horizontal)
    float height;   // Altura del cilindro de acción
};

