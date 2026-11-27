#pragma once

#include "Scene.h"
#include "RenderUtils.hpp"
#include <iostream>
#include <cctype>
#include <vector>
#include "Particle.h"
#include "GravityForce.h"
#include "SpringForce.h"
#include "AnchoredSpringForce.h"

// Práctica 4 - Actividad 2 (opcional): slinky. Cadena vertical de partículas unidas por muelles
class Scene11 : public Scene {
public:
    explicit Scene11(std::string name) : Scene(std::move(name)) {}

    void init() override {
        Particle::setIntegrationMethod(IntegrationMethod::SemiImplicitEuler);

        gravity = new GravityForce(Vector3(0.0f, -9.81f, 0.0f));

        //Anclaje 2 m por encima de la primera partícula
        anchor = new AnchoredSpringForce(m_k, 2.0f, Vector3(0.0f, m_topY + 2.0f, 0.0f), 1.5f);

        //Partículas en vertical, con un color que va de rojo (arriba) a amarillo (abajo)
        for (int i = 0; i < NUM_PARTICLES; ++i) {
            const float t = static_cast<float>(i) / (NUM_PARTICLES - 1);
            Particle* p = new Particle(Vector3(0.0f, m_topY - i * m_spacing, 0.0f), Vector3(0.0f, 0.0f, 0.0f),
                Vector3(0.0f, 0.0f, 0.0f), 0.98f, Vector4(1.0f, t, 0.0f, 1.0f), 1000.0f, 1.0f,
                ParticleShape::Sphere, 0.7f);
            m_particles.push_back(p);
        }

        //Cada pareja consecutiva se une con DOS muelles (uno por partícula)
        for (int i = 0; i < NUM_PARTICLES - 1; ++i) {
            Particle* a = m_particles[i];
            Particle* b = m_particles[i + 1];
            m_links.push_back({ a, new SpringForce(m_k, m_rest, b) });   // Sobre a, tira hacia b
            m_links.push_back({ b, new SpringForce(m_k, m_rest, a) });   // Sobre b, tira hacia a
        }

        printStatus();
    }

    void update(double dt) override {
        // Muelles entre partículas
        for (Link& l : m_links) l.force->updateForce(l.target, dt);

        // Anclaje (sólo mientras está enganchado)
        if (m_anchored) anchor->updateForce(m_particles[0], dt);

        // Gravedad e integración
        for (Particle* p : m_particles) {
            gravity->updateForce(p, dt);
            p->integrate(dt);
        }
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        switch (toupper(key)) {
        case 'L': //Soltar / volver a enganchar el anclaje
            m_anchored = false;
            std::cout << ("Anclaje SOLTADO\n");
            break;
        case 'K': //Duplicar k
            setK(m_k * 2.0f);
            break;
        case 'J': //Dividir k entre 2
            setK(m_k * 0.5f);
            break;
        case 'E': //Cambiar la elongación inicial y reiniciar
            m_spacingIndex = (m_spacingIndex + 1) % 3;
            m_spacing = SPACINGS[m_spacingIndex];
            reset();
            break;
        case 'R': //Reiniciar con la elongación actual
            reset();
            break;
        }
    }

    void cleanup() override {
        for (Link& l : m_links) delete l.force;
        m_links.clear();

        for (Particle* p : m_particles) delete p;
        m_particles.clear();

        delete anchor;
        anchor = nullptr;
        delete gravity;
        gravity = nullptr;
    }

private:
    //Una fuerza de muelle y la partícula sobre la que actúa
    struct Link {
        Particle* target;
        SpringForce* force;
    };

    static const int NUM_PARTICLES = 6;

    //Separaciones iniciales: en reposo, estirado y comprimido (longitud de reposo = 3)
    const float SPACINGS[3] = { 3.0f, 5.0f, 1.5f };

    std::vector<Particle*> m_particles;
    std::vector<Link> m_links;
    GravityForce* gravity = nullptr;
    AnchoredSpringForce* anchor = nullptr;

    float m_k = 50.0f;            // Constante elástica
    const float m_rest = 3.0f;    // Longitud de reposo de cada muelle
    const float m_topY = 40.0f;   // Altura de la primera partícula
    int m_spacingIndex = 0;
    float m_spacing = 3.0f;       // Separación inicial entre partículas
    bool m_anchored = true;

    void reset() {
        for (int i = 0; i < NUM_PARTICLES; ++i) {
            m_particles[i]->setPosition(Vector3(0.0f, m_topY - i * m_spacing, 0.0f));
            m_particles[i]->setVelocity(Vector3(0.0f, 0.0f, 0.0f));
            m_particles[i]->clearForces();
        }
        m_anchored = true;
        printStatus();
    }

    void setK(float k) {
        m_k = k;
        for (Link& l : m_links) l.force->setK(k);
        anchor->setK(k);
        printStatus();
    }

    void printStatus() const {
        std::cout << "Slinky | k = " << m_k
            << " | separacion inicial = " << m_spacing << " (reposo = " << m_rest << ")"
            << " | anclaje: " << (m_anchored ? "enganchado" : "suelto") << "\n";
    }
};
