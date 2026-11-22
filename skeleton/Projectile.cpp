#include "Projectile.h"

Projectile::Projectile(Vector3 Pos, Vector3 Vel, Vector3 Acc, float Damp, float Mass, Vector4 Color)
	: Particle(Pos, Vel, Acc, Damp, Color, 5.0f, Mass) {
}
Projectile::~Projectile() {
	// El destructor de Particle se encarga de liberar renderItem
}

void Projectile::setAcceleration(const Vector3& a) {
	acceleration = a;
}

