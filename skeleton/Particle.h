#pragma once
#include "Vector3D.h"
#include "Scene.h"
#include "RenderUtils.hpp"

// Método de integración usado por todas las partículas
enum class IntegrationMethod { ExplicitEuler, SemiImplicitEuler };

// Forma con la que se dibuja la partícula
enum class ParticleShape { Sphere, Box };

class Particle
{
public:
	Particle(Vector3 Pos, Vector3 Vel, Vector3 Acc = Vector3(0.0f, 0.0f, 0.0f), float Damp = 0.98f,
		Vector4 Color = Vector4(1.0f, 0.0f, 0.0f, 1.0f), float LifeTime = 5.0f, float Mass = 1.0f,
		ParticleShape Shape = ParticleShape::Sphere, float Size = 1.0f);
	virtual ~Particle();

	void integrate(double t);

	// Obtiene la edad actual de la partícula
	double getAge() const;

	// Obtiene el tiempo de vida máximo
	float getLifeTime() const;

	// Verifica si la partícula ha expirado
	bool isAlive() const;

	// Obtiene la posición actual
	Vector3 getPosition() const;

	// Obtiene la velocidad actual
	Vector3 getVelocity() const;

	// Obtiene la masa de la partícula
	float getMass() const;

	// Aplica una fuerza a la partícula (F = m*a, a = F/m)
	void applyForce(Vector3 force);

	// Limpia las fuerzas acumuladas
	void clearForces();

	// Setters
	void setMass(float m);
	void setPosition(const Vector3& p);
	void setVelocity(const Vector3& v);

	float getSize() const;
	void setSize(float s);

	// Método de integración (común a todas las partículas)
	static void setIntegrationMethod(IntegrationMethod m);
	static IntegrationMethod getIntegrationMethod();

protected:
	physx:: PxTransform position;
	Vector3 velocity;
	Vector3 acceleration;
	Vector3 accumulatedForces;		// Fuerzas acumuladas
	float mass;						// Masa de la partícula
	float damping;
	float lifeTime;		// Tiempo de vida máximo en segundos
	double age;			// Edad actual de la partícula
	RenderItem* renderItem;

	Vector4 color;					// Color (se guarda para poder redibujar)
	ParticleShape shape;			// Forma con la que se dibuja
	float size;						// Radio (esfera) o lado (cubo)

	static IntegrationMethod integrationMethod;

	// Crea el RenderItem según la forma y el tamaño actuales
	void createRenderItem();
};

