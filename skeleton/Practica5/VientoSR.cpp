#include "VientoSR.h"

VientoSR::VientoSR(Vector3 vel, float k1, float k2)
{
	_vel = vel;
	_k1 = k1;
	_k2 = k2;
}
void VientoSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	// Diferencia entre la velocidad del aire y la del solido
	const Vector3 diff = _vel - d->getLinearVelocity();

	// F = k1 * diff + k2 * |diff| * diff
	d->addForce(diff * _k1 + diff * (_k2 * diff.magnitude()));
}
