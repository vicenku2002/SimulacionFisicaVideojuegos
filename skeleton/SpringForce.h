#pragma once

#include "ForceGenerator.h"

// Muelle entre la partícula a la que se aplica y otra partícula.
// Ley de Hooke: F = k * (|d| - l0) * d / |d|
// donde d es el vector desde la partícula hasta el otro extremo del muelle.
class SpringForce : public ForceGenerator
{
public:
    // k: constante elástica, restLength: longitud de reposo (l0), other: el otro extremo
    SpringForce(float k, float restLength, Particle* other);

    void updateForce(Particle* particle, double dt) override;

    void setK(float newK) { k = newK; }
    float getK() const { return k; }

    void setRestLength(float l) { restLength = l; }
    float getRestLength() const { return restLength; }

protected:
    // Posición del otro extremo del muelle (el muelle anclado la redefine)
    virtual Vector3 getOtherEnd() const;

    // Fuerza del muelle a partir del vector d (partícula -> otro extremo).
    // La goma elástica la redefine.
    virtual Vector3 computeForce(const Vector3& d) const;

    float k;            // Constante elástica
    float restLength;   // Longitud de reposo
    Particle* other;    // Partícula del otro extremo
};

