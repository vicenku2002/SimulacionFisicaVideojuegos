#pragma once

#include "ForceGenerator.h"
#include "RenderUtils.hpp"

// Empuje de un líquido sobre un cubo:
// E = densidad * V * fracción sumergida * g
// La altura y el volumen se sacan del tamaño de la partícula (lado del cubo).
// Incluye un rozamiento con el líquido: F = -k1 * v * fracción sumergida
class BuoyancyForce : public ForceGenerator
{
public:
    // liquidDensity: kg/m3, surfaceY: altura de la superficie, k1: rozamiento del líquido
    BuoyancyForce(float liquidDensity, float surfaceY, float k1 = 0.0f, float planeSize = 30.0f);
    ~BuoyancyForce();

    void updateForce(Particle* particle, double dt) override;

    // Fracción del cubo que está bajo el agua (0 = fuera, 1 = sumergido del todo)
    float getImmersed(float h, float height) const;

    void setLiquid(float density, float newK1) { liquidDensity = density; k1 = newK1; }
    float getDensity() const { return liquidDensity; }
    float getSurfaceY() const { return surfaceY; }

private:
    float liquidDensity;
    float surfaceY;
    float k1;

    physx::PxTransform planeTransform;   // Posición de la superficie del agua
    RenderItem* plane;                   // Cubo muy plano que representa la superficie
};
