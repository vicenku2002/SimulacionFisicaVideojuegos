#include "WhirlwindForce.h"
#include <cmath>

WhirlwindForce::WhirlwindForce(Vector3 center, float K, float radius, float height, float k1, float k2)
    : WindForce(Vector3(0.0f, 0.0f, 0.0f), center, Vector3(radius, height * 0.5f, radius), k1, k2),
    K(K), radius(radius), height(height)
{
}

Vector3 WhirlwindForce::getWindVelocity(const Vector3& pos) const
{
    //Devuelve el vector velocidad dependiendo de la posición en el torbellino
    return Vector3(
        K * -(pos.z - center.z),
        K * (50.0f - (pos.y - center.y)),
        K * (pos.x - center.x)
    );
}

bool WhirlwindForce::isInside(const Vector3& pos) const
{
    const float dx = pos.x - center.x;
    const float dz = pos.z - center.z;
    const float dy = pos.y - center.y;

    // Dentro del cilindro: distancia horizontal menor que el radio y altura entre 0 y height
    return (dx * dx + dz * dz) <= radius * radius && dy >= 0.0f && dy <= height;
}