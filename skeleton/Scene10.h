#pragma once

#include "Scene.h"
#include "RenderUtils.hpp"
#include <iostream>
#include <cctype>
#include <vector>
#include "Particle.h"
#include "GravityForce.h"
#include "WindForce.h"
#include "SpringForce.h"
#include "ElasticBandForce.h"

//Práctica 4 - Actividad 2: dos partículas unidas por un muelle y dos unidas por una goma elástica
class Scene10 : public Scene {
public:
    explicit Scene10(std::string name) : Scene(std::move(name)) {}

    void init() override {
        Particle::setIntegrationMethod(IntegrationMethod::SemiImplicitEuler);

        gravity = new GravityForce(Vector3(0.0f, -9.81f, 0.0f));

        //Viento en +z que cubre toda la escena (empieza desactivado)
        wind = new WindForce(Vector3(0.0f, 0.0f, 15.0f), Vector3(0.0f, 0.0f, 0.0f),
            Vector3(500.0f, 500.0f, 500.0f), 1.0f, 0.0f);
        wind->setActive(false);

        //Pareja con muelle (azul) en z = -10 y pareja con goma (naranja) en z = +10
        createPair(-10.0f, false, Vector4(0.2f, 0.4f, 1.0f, 1.0f), Vector4(0.0f, 1.0f, 1.0f, 1.0f));
        createPair(10.0f, true, Vector4(1.0f, 0.5f, 0.0f, 1.0f), Vector4(1.0f, 1.0f, 0.0f, 1.0f));

        printStatus();
    }

    void update(double dt) override {
        for (Pair& pr : m_pairs) {
            //Fuerza de la unión: cada partícula recibe la suya
            pr.forceOnA->updateForce(pr.a, dt);
            pr.forceOnB->updateForce(pr.b, dt);

            //Resto de fuerzas del entorno
            for (Particle* p : { pr.a, pr.b }) {
                if (m_gravityOn) gravity->updateForce(p, dt);
                wind->updateForce(p, dt);
            }

            //Empujón temporal sobre la partícula pesada (B)
            if (m_pushTime > 0.0) pr.b->applyForce(m_pushForce);

            pr.a->integrate(dt);
            pr.b->integrate(dt);
        }

        if (m_pushTime > 0.0) m_pushTime -= dt;
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        switch (toupper(key)) {
        case 'P': //Separar: empuja B hacia fuera (estira la unión)
            m_pushForce = Vector3(150.0f, 0.0f, 0.0f);
            m_pushTime = 0.3;
            break;
        case 'O': //Juntar: empuja B hacia A (comprime la unión)
            m_pushForce = Vector3(-150.0f, 0.0f, 0.0f);
            m_pushTime = 0.3;
            break;
        case 'K': //Duplicar k
            setK(m_k * 2.0f);
            break;
        case 'J': //Dividir k entre 2
            setK(m_k * 0.5f);
            break;
        case 'G': //Gravedad
            m_gravityOn = !m_gravityOn;
            printStatus();
            break;
        case 'H': //Viento
            wind->setActive(!wind->isActive());
            printStatus();
            break;
        case 'R': //Reiniciar posiciones
            resetPairs();
            break;
        }
    }

    void cleanup() override {
        for (Pair& pr : m_pairs) {
            delete pr.a;
            delete pr.b;
            delete pr.forceOnA;
            delete pr.forceOnB;
        }
        m_pairs.clear();

        delete gravity;
        gravity = nullptr;
        delete wind;
        wind = nullptr;
    }

private:
    // Dos partículas y las dos fuerzas que las unen
    struct Pair {
        Particle* a;
        Particle* b;
        SpringForce* forceOnA;   // Se aplica a A, tira hacia B
        SpringForce* forceOnB;   // Se aplica a B, tira hacia A
        float z;
    };

    std::vector<Pair> m_pairs;
    GravityForce* gravity = nullptr;
    WindForce* wind = nullptr;

    float m_k = 20.0f;              // Constante elástica
    const float m_rest = 10.0f;     // Longitud de reposo
    bool m_gravityOn = false;       // Empieza sin gravedad para ver mejor la unión
    double m_pushTime = 0.0;
    Vector3 m_pushForce = Vector3(0.0f, 0.0f, 0.0f);

    void createPair(float z, bool elastic, Vector4 colorA, Vector4 colorB) {
        Pair pr;
        pr.z = z;

        // A: ligera (masa 1). B: pesada (masa 3) y algo más grande. Separadas justo l0
        pr.a = new Particle(Vector3(-5.0f, 20.0f, z), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f),
            0.99f, colorA, 1000.0f, 1.0f, ParticleShape::Sphere, 1.0f);
        pr.b = new Particle(Vector3(5.0f, 20.0f, z), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f),
            0.99f, colorB, 1000.0f, 3.0f, ParticleShape::Sphere, 1.5f);

        if (elastic) {
            pr.forceOnA = new ElasticBandForce(m_k, m_rest, pr.b);
            pr.forceOnB = new ElasticBandForce(m_k, m_rest, pr.a);
        }
        else {
            pr.forceOnA = new SpringForce(m_k, m_rest, pr.b);
            pr.forceOnB = new SpringForce(m_k, m_rest, pr.a);
        }

        m_pairs.push_back(pr);
    }

    void resetPairs() {
        for (Pair& pr : m_pairs) {
            pr.a->setPosition(Vector3(-5.0f, 20.0f, pr.z));
            pr.b->setPosition(Vector3(5.0f, 20.0f, pr.z));
            pr.a->setVelocity(Vector3(0.0f, 0.0f, 0.0f));
            pr.b->setVelocity(Vector3(0.0f, 0.0f, 0.0f));
            pr.a->clearForces();
            pr.b->clearForces();
        }
        m_pushTime = 0.0;
    }

    void setK(float k) {
        m_k = k;
        for (Pair& pr : m_pairs) {
            pr.forceOnA->setK(k);
            pr.forceOnB->setK(k);
        }
        printStatus();
    }

    void printStatus() const {
        std::cout << "k = " << m_k
            << " | Gravedad: " << (m_gravityOn ? "ON" : "OFF")
            << " | Viento: " << (wind->isActive() ? "ON" : "OFF") << "\n";
    }
};
