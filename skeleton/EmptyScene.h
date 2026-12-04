#pragma once

#include "Scene.h"
#include "RenderUtils.hpp"
#include <vector>
#include "Vector3D.h"
#include "Projectile.h"
#include <iostream>

using namespace std;

// Estructura para configurar un tipo de proyectil
struct ProjectileType {
	float velocity;
	float damping;
	float radius;
	Vector4 color;
};

class EmptyScene : public Scene {
public:
	explicit EmptyScene(std::string name) : Scene(std::move(name)) {}

	void init() override {
		
	}

	void update(double dt) override {

	}

	void keyPress(unsigned char key, const physx::PxTransform& camera) override {
		
	}

	void cleanup() override {
		
	}

private:
	
};
