#pragma once

#include "Scene.h"
#include "RenderUtils.hpp"
#include <iostream>
#include <cctype>
#include "Particle.h"
#include "GravityForce.h"
#include "BuoyancyForce.h"

// Práctica 4 - Actividad 3: flotación de un cubo en distintos líquidos
class Scene12 : public Scene {
public:
    explicit Scene12(std::string name) : Scene(std::move(name)) {}

    void init() override {
        Particle::setIntegrationMethod(IntegrationMethod::SemiImplicitEuler);

        gravity = new GravityForce(Vector3(0.0f, -9.81f, 0.0f));

        // Superficie del agua en y = 0
        buoyancy = new BuoyancyForce(LIQUIDS[0].density, 0.0f, LIQUIDS[0].k1);

        // Cubo marrón de 2 m de lado (8 m3) y 4000 kg: debe flotar sumergido a la mitad
        box = new Particle(m_startPos, Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f),
            0.99f, Vector4(0.6f, 0.35f, 0.1f, 1.0f), 100000.0f, 4000.0f,
            ParticleShape::Box, 2.0f);

        printStatus();
    }

    void update(double dt) override {
        gravity->updateForce(box, dt);
        buoyancy->updateForce(box, dt);
        box->integrate(dt);

        // Fondo: si se hunde, se queda quieto al llegar abajo
        Vector3 pos = box->getPosition();
        if (pos.y < FLOOR_Y) {
            box->setPosition(Vector3(pos.x, FLOOR_Y, pos.z));
            box->setVelocity(Vector3(0.0f, 0.0f, 0.0f));
        }
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        switch (toupper(key)) {
        case 'M': // Más masa
            box->setMass(box->getMass() + 1000.0f);
            printStatus();
            break;
        case 'N': // Menos masa
            if (box->getMass() > 1000.0f) box->setMass(box->getMass() - 1000.0f);
            printStatus();
            break;
        case 'T': // Más tamaño (volumen)
            box->setSize(box->getSize() + 0.25f);
            printStatus();
            break;
        case 'Y': // Menos tamaño (volumen)
            if (box->getSize() > 0.5f) box->setSize(box->getSize() - 0.25f);
            printStatus();
            break;
        case 'L': // Cambiar de líquido
            m_liquid = (m_liquid + 1) % NUM_LIQUIDS;
            buoyancy->setLiquid(LIQUIDS[m_liquid].density, LIQUIDS[m_liquid].k1);
            printStatus();
            break;
        case 'E': // Equilibrio exacto: masa = densidad * volumen (Fg = E)
        {
            const float s = box->getSize();
            box->setMass(LIQUIDS[m_liquid].density * s * s * s);
            printStatus();
            break;
        }
        case 'R': // Soltar de nuevo desde arriba
            box->setPosition(m_startPos);
            box->setVelocity(Vector3(0.0f, 0.0f, 0.0f));
            box->clearForces();
            break;
        }
    }

    void cleanup() override {
        delete box;
        box = nullptr;
        delete buoyancy;    // Su destructor borra el plano del agua
        buoyancy = nullptr;
        delete gravity;
        gravity = nullptr;
    }

private:
    struct Liquid {
        const char* name;
        float density;   // kg/m3
        float k1;        // Rozamiento (más viscoso = más alto).
    };

    static const int NUM_LIQUIDS = 4;
    const Liquid LIQUIDS[NUM_LIQUIDS] = {
        { "Agua",          1000.0f,  4000.0f },
        { "Agua salada",   1025.0f,  4200.0f },
        { "Aceite",         920.0f, 20000.0f },
        { "Mercurio",     13600.0f,  6000.0f }
    };

    const float FLOOR_Y = -15.0f;
    const Vector3 m_startPos = Vector3(0.0f, 10.0f, 0.0f);

    Particle* box = nullptr;
    GravityForce* gravity = nullptr;
    BuoyancyForce* buoyancy = nullptr;
    int m_liquid = 0;


    //Lo he hecho con IA

    void printStatus() const {
        const float s = box->getSize();
        const float volume = s * s * s;
        const float m = box->getMass();
        const float density = LIQUIDS[m_liquid].density;
        const float maxBuoyancyMass = density * volume;   // Masa que el empuje máximo puede sostener

        std::cout << LIQUIDS[m_liquid].name << " (" << density << " kg/m3) | masa = " << m
            << " kg | lado = " << s << " m | V = " << volume << " m3 -> ";

        if (m < maxBuoyancyMass * 0.999f)
            std::cout << "FLOTA (sumergido " << (100.0f * m / maxBuoyancyMass) << " %)\n";
        else if (m > maxBuoyancyMass * 1.001f)
            std::cout << "SE HUNDE\n";
        else
            std::cout << "EQUILIBRIO (Fg = E)\n";
    }
};