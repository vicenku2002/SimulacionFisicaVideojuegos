#pragma once

#include "Scene.h"
#include "RenderUtils.hpp"
#include <vector>
#include <iostream>
#include "ParticleGenerator.h"
#include "GravityForce.h"
#include "WhirlwindForce.h"

// Actividad 3: torbellino aplicado a partículas de distintas masas
class Scene7 : public Scene {
public:
    explicit Scene7(std::string name) : Scene(std::move(name)) {}

    void init() override {
        gravity = new GravityForce(Vector3(0.0f, -9.81f, 0.0f));

        // Torbellino centrado en el origen, radio 30, altura 60
        whirlwind = new WhirlwindForce(Vector3(0.0f, 0.0f, 0.0f), 0.5f, 30.0f, 60.0f, 1.0f, 0.0f);

        m_forces.push_back(gravity);
        m_forces.push_back(whirlwind);

        const Vector3 vel(0.0f, 0.0f, 0.0f);
        const Vector3 variance(1.0f, 0.5f, 1.0f);
        const Vector3 noAcc(0.0f, 0.0f, 0.0f);
        const float damping = 0.98f;
        const float rate = 4.0f;
        const float lifeTime = 12.0f;
        const float radius = 150.0f;

        // Blanco: masa 1 (sube alto)
        ParticleGenerator* light = new ParticleGenerator(Vector3(10.0f, 1.0f, 0.0f), vel, noAcc, damping,
            Vector4(1.0f, 1.0f, 1.0f, 1.0f), rate, lifeTime, radius, 1.0f);

        // Cian: masa 2 (sube menos)
        ParticleGenerator* medium = new ParticleGenerator(Vector3(-10.0f, 1.0f, 0.0f), vel, noAcc, damping,
            Vector4(0.0f, 1.0f, 1.0f, 1.0f), rate, lifeTime, radius, 2.0f);

        // Naranja: masa 5 (demasiado pesada para elevarse)
        ParticleGenerator* heavy = new ParticleGenerator(Vector3(0.0f, 1.0f, 10.0f), vel, noAcc, damping,
            Vector4(1.0f, 0.5f, 0.0f, 1.0f), rate, lifeTime, radius, 5.0f);

        for (ParticleGenerator* pg : { light, medium, heavy }) {
            pg->setVelocityVariance(variance);
            pg->addForceGenerator(gravity);
            pg->addForceGenerator(whirlwind);
            m_generators.push_back(pg);
        }
    }

    void update(double dt) override {
        for (ForceGenerator* f : m_forces) f->update(dt);
        for (ParticleGenerator* pg : m_generators) pg->update(dt);
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        switch (toupper(key)) {
        case 'R':
            for (ParticleGenerator* pg : m_generators) pg->clear();
            break;
        case 'G': // Activar/desactivar el torbellino
            whirlwind->setActive(!whirlwind->isActive());
            std::cout << "Torbellino " << (whirlwind->isActive() ? "activado" : "desactivado") << "\n";
            break;
        case 'T': // Alternar flujo laminar / turbulento
            whirlwind->setK2(whirlwind->getK2() > 0.0f ? 0.0f : 0.02f);
            std::cout << "k2 = " << whirlwind->getK2() << "\n";
            break;
        case 'K': // Aumentar intensidad
            whirlwind->setK(whirlwind->getK() + 0.1f);
            std::cout << "K = " << whirlwind->getK() << "\n";
            break;
        case 'J': // Disminuir intensidad
            float newK = whirlwind->getK() - 0.1f;
            whirlwind->setK(newK > 0.0f ? newK : 0.0f);
            std::cout << "K = " << whirlwind->getK() << "\n";
            break;
        }
    }

    void cleanup() override {
        for (ParticleGenerator* pg : m_generators) delete pg;
        m_generators.clear();

        for (ForceGenerator* f : m_forces) delete f;
        m_forces.clear();
        gravity = nullptr;
        whirlwind = nullptr;
    }

private:
    std::vector<ParticleGenerator*> m_generators;
    std::vector<ForceGenerator*> m_forces;
    GravityForce* gravity = nullptr;
    WhirlwindForce* whirlwind = nullptr;
};