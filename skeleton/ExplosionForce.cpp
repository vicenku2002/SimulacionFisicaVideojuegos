#include "ExplosionForce.h"
#include <cmath>

ExplosionForce::ExplosionForce(Vector3 center, float K, float radius, float tau, float expansionSpeed)
    : center(center), K(K), radius(radius), tau(tau), expansionSpeed(expansionSpeed),
    expanding(false), active(false), time(0.0)
{
}

void ExplosionForce::trigger()
{
    active = true;
    time = 0.0;
}

void ExplosionForce::update(double dt)
{
    if (!active) return;

    time += dt;

    // A partir de 4*tau la explosión prácticamente se ha desvanecido
    if (time >= 4.0 * tau) {
        active = false;
    }
}

float ExplosionForce::getCurrentRadius() const
{
    if (expanding) {
        return expansionSpeed * static_cast<float>(time);   // R = ve * t
    }
    return radius;
}

void ExplosionForce::updateForce(Particle* particle, double dt)
{
    if (!active || particle == nullptr || particle->getMass() <= 0.0f) return;

    // Vector desde el centro de la explosión hasta la partícula
    const Vector3 d = particle->getPosition() - center;
    const float r = d.magnitude();

    // Fuera del radio (o justo en el centro, para no dividir entre 0): sin fuerza
    if (r >= getCurrentRadius() || r < 0.001f) return;

    // K / r^2 * e^(-t/tau)
    const float intensity = (K / (r * r)) * std::exp(-static_cast<float>(time) / tau);

    particle->applyForce(d * intensity);
}
