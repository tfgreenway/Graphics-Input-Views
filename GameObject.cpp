#include "GameObject.h"
#include "Physics.h"

void GameObject::createPhysicsBody(
    Physics& physics,
    b2BodyType type,
    float x,
    float y,
    float width,
    float height,
    float density)
{
    b2Body* body = physics.createGameObjectBody(this, type, x, y, width, height, density);
    setPhysicsBody(body);
} 