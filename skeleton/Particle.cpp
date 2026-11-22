#include "Particle.h"
#include <cmath>
#include <iostream>

// Método de integración por defecto: Euler semi-implícito
IntegrationMethod Particle::integrationMethod = IntegrationMethod::SemiImplicitEuler;

Particle::Particle(Vector3 Pos, Vector3 Vel, Vector3 Acc, float Damp, Vector4 Color, float LifeTime, float Mass,
	ParticleShape Shape, float Size) {
	position = physx::PxTransform(Pos.x, Pos.y, Pos.z);
	velocity = Vel;
	acceleration = Acc;
	damping = Damp;
	lifeTime = LifeTime;
	mass = Mass;
	age = 0.0;
	accumulatedForces = Vector3(0.0f, 0.0f, 0.0f);
	color = Color;
	shape = Shape;
	size = Size;
	renderItem = nullptr;

	createRenderItem();
}

Particle::~Particle() {
	if (renderItem) renderItem->release(); // Liberar el RenderItem
}

void Particle::createRenderItem() {
	physx::PxShape* pxShape;

	if (shape == ParticleShape::Box) {
		// PxBoxGeometry recibe la MITAD del lado en cada eje
		const float half = size * 0.5f;
		pxShape = CreateShape(physx::PxBoxGeometry(half, half, half));
	}
	else {
		pxShape = CreateShape(physx::PxSphereGeometry(size));
	}

	renderItem = new RenderItem(pxShape, &position, color);
}

void Particle::integrate(double t) {

	const float dt = static_cast<float>(t);

	// Aceleración total: aceleración base + fuerzas / masa  (a = a0 + F/m)
	const Vector3 totalAcceleration = acceleration + accumulatedForces / mass;

	// Damping exponencial (damping por segundo -> damping ^ dt)
	const float dampFactor = std::pow(damping, dt);

	if (integrationMethod == IntegrationMethod::ExplicitEuler) {
		// Euler EXPLÍCITO: la posición avanza con la velocidad ANTERIOR
		// p(t+dt) = p(t) + v(t) * dt
		// v(t+dt) = v(t) + a * dt
		position.p += velocity * dt;
		velocity += totalAcceleration * dt;
		velocity *= dampFactor;
	}
	else {
		// Euler SEMI-IMPLÍCITO: primero la velocidad y luego la posición con la velocidad NUEVA
		// v(t+dt) = v(t) + a * dt
		// p(t+dt) = p(t) + v(t+dt) * dt
		velocity += totalAcceleration * dt;
		velocity *= dampFactor;
		position.p += velocity * dt;
	}

	// Incrementa la edad de la partícula
	age += t;

	// Limpia las fuerzas acumuladas para el siguiente frame
	accumulatedForces = Vector3(0.0f, 0.0f, 0.0f);
}

double Particle::getAge() const {
	return age;
}

float Particle::getLifeTime() const {
	return lifeTime;
}

bool Particle::isAlive() const {
	return age < lifeTime;
}

Vector3 Particle::getPosition() const {
	return Vector3(position.p.x, position.p.y, position.p.z);
}

Vector3 Particle::getVelocity() const {
	return velocity;
}

float Particle::getMass() const {
	return mass;
}

void Particle::applyForce(Vector3 force) {
	accumulatedForces.x += force.x;
	accumulatedForces.y += force.y;
	accumulatedForces.z += force.z;
}

void Particle::clearForces() {
	accumulatedForces = Vector3(0.0f, 0.0f, 0.0f);
}

void Particle::setMass(float m) {
	mass = m;
}

void Particle::setPosition(const Vector3& p) {
	position.p = p;
}

void Particle::setVelocity(const Vector3& v) {
	velocity = v;
}

float Particle::getSize() const {
	return size;
}

void Particle::setSize(float s) {
	size = s;

	// Se destruye el dibujo anterior y se crea uno nuevo con el tamaño actualizado
	if (renderItem) renderItem->release();
	createRenderItem();
}

void Particle::setIntegrationMethod(IntegrationMethod m) {
	integrationMethod = m;
}

IntegrationMethod Particle::getIntegrationMethod() {
	return integrationMethod;
}
