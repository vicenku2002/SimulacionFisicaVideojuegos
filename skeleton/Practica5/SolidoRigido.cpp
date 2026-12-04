#include "SolidoRigido.h"

SolidoRigido::SolidoRigido(PxRigidActor* actor, RenderItem* renderItem, const std::string& nombre, float vidaMax)
{
	_actor = actor;
	_renderItem = renderItem;
	_nombre = nombre;
	_vida = 0.0f;
	_vidaMax = vidaMax;
}

SolidoRigido::~SolidoRigido()
{
	_renderItem->release();
	_actor->release();
}

void SolidoRigido::aplicarParPuro(Vector3 par)
{
	PxRigidDynamic* d = comprobarDinamico();
	if (d) d->addTorque(par);
}

void SolidoRigido::bloquearTraslacion()
{
	PxRigidDynamic* d = comprobarDinamico();
	if (d) d->setRigidDynamicLockFlags(PxRigidDynamicLockFlag::eLOCK_LINEAR_X | PxRigidDynamicLockFlag::eLOCK_LINEAR_Y | PxRigidDynamicLockFlag::eLOCK_LINEAR_Z);
}

Vector3 SolidoRigido::calcularInerciaCaja(float masa, Vector3 mitades)
{
	//Cuboide solido: I_x = m/12 * (h^2 + d^2), con w, h, d los lados completos.
	//Los lados completos son el doble de las semi-medidas.
	const float w = 2.0f * mitades.x;
	const float h = 2.0f * mitades.y;
	const float d = 2.0f * mitades.z;

	return Vector3(
		masa / 12.0f * (h * h + d * d),   //I_x
		masa / 12.0f * (w * w + d * d),   //I_y
		masa / 12.0f * (w * w + h * h)    //I_z
	);
}
