#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad, float k1, float radio)
{
	_centro = centro;
	_intensidad = intensidad;
	_k1 = k1;
	_radio = radio;
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	// Posicion del solido respecto al centro del torbellino
	const Vector3 r = d->getGlobalPose().p - _centro;

	// Fuera del radio de accion: sin fuerza
	if (r.x * r.x + r.z * r.z > _radio * _radio) return;

	// Velocidad del aire en ese punto: giro alrededor del eje Y + empuje hacia arriba
	const Vector3 vTorbellino = Vector3(-r.z, 50.0f - r.y, r.x) * _intensidad;

	// Fuerza de arrastre hacia esa velocidad
	d->addForce((vTorbellino - d->getLinearVelocity()) * _k1);
}
