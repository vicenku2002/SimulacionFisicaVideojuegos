#pragma once

#include "SpringForce.h"
#include "RenderUtils.hpp"

// Muelle que une una partícula a un punto fijo (anclaje).
// El anclaje se dibuja como un cubo pequeño.
class AnchoredSpringForce : public SpringForce
{
public:
    AnchoredSpringForce(float k, float restLength, Vector3 anchorPos, float cubeSize = 1.0f);
    ~AnchoredSpringForce();

    Vector3 getAnchor() const { return anchorTransform.p; }

protected:
    // El otro extremo es el punto de anclaje
    Vector3 getOtherEnd() const override;
    // El anclaje está quieto
    Vector3 getOtherVelocity() const override;

private:
    physx::PxTransform anchorTransform;   // Posición del anclaje (la usa el RenderItem)
    RenderItem* anchorItem;               // Cubo que representa el anclaje
};
