#pragma once

#include "Scene.h"
#include "RenderUtils.hpp"
#include <vector>
#include <iostream>
#include <cctype>
#include "Particle.h"
#include "GravityForce.h"
#include "ExplosionForce.h"

// Actividad 4: explosión sobre partículas de distintas masas
class Scene8 : public Scene {
public:
    explicit Scene8(std::string name) : Scene(std::move(name)) {}

    void init() override {
        gravity = new GravityForce(Vector3(0.0f, -9.81f, 0.0f));

        // Centro, K, radio, tau, velocidad de la onda expansiva
        explosion = new ExplosionForce(m_center, 1000.0f, 15.0f, 0.3f, 20.0f);

        spawnParticles();
    }

    void update(double dt) override {
        // Las fuerzas se actualizan una sola vez por frame
        explosion->update(dt);

        for (Particle* p : m_particles) {
            explosion->updateForce(p, dt);
            if (m_exploded) gravity->updateForce(p, dt);   // Gravedad solo tras la explosión
            p->integrate(dt);
        }
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        switch (toupper(key)) {
        case 'X': // Detonar
            explosion->trigger();
            m_exploded = true;
            std::cout << "BOOM! (onda expansiva " << (explosion->isExpanding() ? "ON" : "OFF") << ")\n";
            break;
        case 'O': // Activar/desactivar la onda expansiva
            explosion->setExpanding(!explosion->isExpanding());
            std::cout << "Onda expansiva " << (explosion->isExpanding() ? "activada" : "desactivada") << "\n";
            break;
        case 'R': // Volver a colocar las partículas
            clearParticles();
            spawnParticles();
            m_exploded = false;
            break;
        }
    }

    void cleanup() override {
        clearParticles();

        delete gravity;
        gravity = nullptr;
        delete explosion;
        explosion = nullptr;
    }

private:
    std::vector<Particle*> m_particles;
    GravityForce* gravity = nullptr;
    ExplosionForce* explosion = nullptr;
    Vector3 m_center = Vector3(0.0f, 20.0f, 0.0f);
    bool m_exploded = false;

    // Crea una rejilla 5x5x5 de partículas alrededor del centro, con masas alternas
    // Esto lo he buscado en internet
    void spawnParticles() {
        const float spacing = 4.0f;

        for (int i = -2; i <= 2; ++i)
            for (int j = -2; j <= 2; ++j)
                for (int k = -2; k <= 2; ++k) {
                    if (i == 0 && j == 0 && k == 0) continue;   // Sin partícula en el centro exacto

                    Vector3 pos = m_center + Vector3(i * spacing, j * spacing, k * spacing);

                    float mass;
                    Vector4 color;
                    switch ((i + j + k + 6) % 3) {
                    case 0:  mass = 1.0f;  color = Vector4(1.0f, 1.0f, 1.0f, 1.0f); break;  // Blanca: ligera
                    case 1:  mass = 5.0f;  color = Vector4(1.0f, 1.0f, 0.0f, 1.0f); break;  // Amarilla: media
                    default: mass = 20.0f; color = Vector4(1.0f, 0.0f, 0.0f, 1.0f); break;  // Roja: pesada
                    }

                    // Pos, Vel, Acc, Damping, Color, LifeTime, Mass
                    m_particles.push_back(new Particle(pos, Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f),
                        0.98f, color, 1000.0f, mass));
                }
    }

    void clearParticles() {
        for (Particle* p : m_particles) delete p;
        m_particles.clear();
    }
};