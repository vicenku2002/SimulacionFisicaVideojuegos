#pragma once

#include "ForceGenerator.h"

// Generador de fuerzas de explosión.
// F = K / r^2 * (x - xc) * e^(-t / tau)   si r < R
// Con onda expansiva activada, el radio crece con el tiempo: R = ve * t
class ExplosionForce : public ForceGenerator
{
public:
    // center: centro de la explosión, K: intensidad, radius: radio fijo
    // tau: constante de tiempo, expansionSpeed: velocidad de la onda expansiva
    ExplosionForce(Vector3 center, float K, float radius, float tau, float expansionSpeed = 20.0f);

    void updateForce(Particle* particle, double dt) override;

    // Avanza el tiempo de la explosión (una vez por frame)
    void update(double dt) override;

    // Detona la explosión (reinicia el tiempo)
    void trigger();

    bool isActive() const { return active; }
    void setCenter(Vector3 c) { center = c; }

    void setExpanding(bool e) { expanding = e; }
    bool isExpanding() const { return expanding; }

    // Radio actual: fijo o creciente según la onda expansiva
    float getCurrentRadius() const;

protected:
    Vector3 center;
    float K;
    float radius;
    float tau;
    float expansionSpeed;
    bool expanding;
    bool active;
    double time;     // Tiempo transcurrido desde la detonación
};
