#include "AnchoredSpringForce.h"

AnchoredSpringForce::AnchoredSpringForce(float k, float restLength, Vector3 anchorPos, float cubeSize)
    : SpringForce(k, restLength, nullptr),          // No hay partícula en el otro extremo
    anchorTransform(anchorPos.x, anchorPos.y, anchorPos.z)
{
    const float half = cubeSize * 0.5f;
    physx::PxShape* cube = CreateShape(physx::PxBoxGeometry(half, half, half));

    // Cubo gris para el anclaje
    anchorItem = new RenderItem(cube, &anchorTransform, Vector4(0.6f, 0.6f, 0.6f, 1.0f));
}

AnchoredSpringForce::~AnchoredSpringForce()
{
    if (anchorItem) anchorItem->release();
}

Vector3 AnchoredSpringForce::getOtherEnd() const
{
    return anchorTransform.p;
}

Vector3 AnchoredSpringForce::getOtherVelocity() const
{
    return Vector3(0.0f, 0.0f, 0.0f);
}