#pragma once

#include "ForceGenerator.h"

// Muelle entre la partícula a la que se aplica y otra partícula.
// Ley de Hooke con amortiguamiento:
// F = k * (|d| - l0) * u  -  b * (vRel · u) * u
// donde d es el vector desde la partícula hasta el otro extremo, u = d / |d|
// y vRel la velocidad de la partícula respecto al otro extremo.
class SpringForce : public ForceGenerator
{
public:
    // k: constante elástica, restLength: longitud de reposo (l0), other: el otro extremo
    // b: coeficiente de amortiguamiento (0 = sin amortiguamiento)
    SpringForce(float k, float restLength, Particle* other, float b = 0.0f);

    void updateForce(Particle* particle, double dt) override;

    void setK(float newK) { k = newK; }
    float getK() const { return k; }

    void setRestLength(float l) { restLength = l; }
    float getRestLength() const { return restLength; }

    void setB(float newB) { b = newB; }
    float getB() const { return b; }

protected:
    // Posición del otro extremo del muelle
    virtual Vector3 getOtherEnd() const;

    // Velocidad del otro extremo
    virtual Vector3 getOtherVelocity() const;

    // Fuerza elástica a partir del vector d (partícula -> otro extremo).
    // La goma elástica la redefine.
    virtual Vector3 computeForce(const Vector3& d) const;

    // Indica si el muelle está en tensión (si no, tampoco hay amortiguamiento).
    // Un muelle siempre lo está; la goma sólo cuando está estirada.
    virtual bool isTense(const Vector3& d) const { return true; }

    float k;            // Constante elástica
    float restLength;   // Longitud de reposo
    Particle* other;    // Partícula del otro extremo
    float b;            // Coeficiente de amortiguamiento
};