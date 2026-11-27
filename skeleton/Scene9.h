#pragma once

#include "Scene.h"
#include "RenderUtils.hpp"
#include <iostream>
#include <cctype>
#include <cmath>
#include "Particle.h"
#include "GravityForce.h"
#include "AnchoredSpringForce.h"

// Práctica 4 - Actividad 1: partícula unida a un punto fijo mediante un muelle
// (+ opcional: amortiguamiento subamortiguado, crítico y sobreamortiguado)
class Scene9 : public Scene {
public:
    explicit Scene9(std::string name) : Scene(std::move(name)) {}

    void init() override {
        // Volver al método por defecto al entrar en la escena
        Particle::setIntegrationMethod(IntegrationMethod::SemiImplicitEuler);

        gravity = new GravityForce(Vector3(0.0f, -9.81f, 0.0f));

        // Muelle: k = 10, longitud de reposo = 10, anclaje en (0, 30, 0)
        spring = new AnchoredSpringForce(10.0f, 10.0f, m_anchorPos, 2.0f);

        // Partícula azul colgando 15 m por debajo del anclaje (muelle estirado 5 m).
        // Damping 1.0: sin rozamiento numérico, para que sólo amortigüe el muelle
        particle = new Particle(m_startPos, Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f),
            1.0f, Vector4(0.2f, 0.6f, 1.0f, 1.0f), 1000.0f, 1.0f);

        applyDamping();
    }

    void update(double dt) override {
        // Fuerzas sobre la partícula
        spring->updateForce(particle, dt);
        if (m_gravityOn) gravity->updateForce(particle, dt);

        // Empujón temporal: una fuerza horizontal durante un periodo breve
        if (m_pushTime > 0.0) {
            particle->applyForce(m_pushForce);
            m_pushTime -= dt;
        }

        particle->integrate(dt);
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        switch (toupper(key)) {
        case 'P': // Empujón: fuerza durante 0.3 s
            m_pushTime = 0.3;
            std::cout << "Empujon!\n";
            break;
        case 'K': // Duplicar k
            spring->setK(spring->getK() * 2.0f);
            applyDamping();     // b_c depende de k
            break;
        case 'J': // Dividir k entre 2
            spring->setK(spring->getK() * 0.5f);
            applyDamping();
            break;
        case 'B': // Cambiar el tipo de amortiguamiento
            m_dampingMode = (m_dampingMode + 1) % 4;
            applyDamping();
            break;
        case 'I': // Cambiar el método de integración
            if (Particle::getIntegrationMethod() == IntegrationMethod::SemiImplicitEuler)
                Particle::setIntegrationMethod(IntegrationMethod::ExplicitEuler);
            else
                Particle::setIntegrationMethod(IntegrationMethod::SemiImplicitEuler);
            printStatus();
            break;
        case 'G': // Activar/desactivar la gravedad
            m_gravityOn = !m_gravityOn;
            printStatus();
            break;
        case 'R': // Reiniciar la partícula
            particle->setPosition(m_startPos);
            particle->setVelocity(Vector3(0.0f, 0.0f, 0.0f));
            particle->clearForces();
            m_pushTime = 0.0;
            break;
        }
    }

    void cleanup() override {
        delete particle;
        particle = nullptr;
        delete spring;      // Su destructor borra el cubo del anclaje
        spring = nullptr;
        delete gravity;
        gravity = nullptr;
    }

private:
    Particle* particle = nullptr;
    AnchoredSpringForce* spring = nullptr;
    GravityForce* gravity = nullptr;

    const Vector3 m_anchorPos = Vector3(0.0f, 30.0f, 0.0f);
    const Vector3 m_startPos = Vector3(0.0f, 15.0f, 0.0f);
    const Vector3 m_pushForce = Vector3(100.0f, 0.0f, 0.0f);   // Fuerza del empujón (N)

    bool m_gravityOn = true;
    double m_pushTime = 0.0;    // Tiempo que le queda al empujón

    // 0 = sin amortiguamiento, 1 = subamortiguado, 2 = crítico, 3 = sobreamortiguado
    int m_dampingMode = 0;
    const float DAMPING_FACTORS[4] = { 0.0f, 0.2f, 1.0f, 4.0f };     // b = factor * b_c
    const char* DAMPING_NAMES[4] = { "sin amortiguamiento", "subamortiguado", "critico", "sobreamortiguado" };

    // Amortiguamiento crítico: b_c = 2 * sqrt(k * m)
    float criticalDamping() const {
        return 2.0f * std::sqrt(spring->getK() * particle->getMass());
    }

    // Recalcula b según el modo actual (hay que llamarlo cada vez que cambia k)
    void applyDamping() {
        spring->setB(DAMPING_FACTORS[m_dampingMode] * criticalDamping());
        printStatus();
    }

    void printStatus() const {
        std::cout << "k = " << spring->getK()
            << " | b = " << spring->getB() << " (b_c = " << criticalDamping() << ", "
            << DAMPING_NAMES[m_dampingMode] << ")"
            << " | Metodo: " << (Particle::getIntegrationMethod() == IntegrationMethod::ExplicitEuler
                ? "Euler explicito" : "Euler semi-implicito")
            << " | Gravedad: " << (m_gravityOn ? "ON" : "OFF") << "\n";
    }
};