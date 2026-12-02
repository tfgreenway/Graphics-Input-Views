#include "Physics.h"
#include <cstdint>

Physics::Physics()
    : world(b2Vec2(0.0f, 9.8f))
{
    world.SetContactListener(&contactListener);
}

b2Body* Physics::createBody(const b2BodyDef& bodyDef)
{
    return world.CreateBody(&bodyDef);
}

b2Body* Physics::createBody(b2BodyType type, float x, float y)
{
    b2BodyDef bodyDef;
    bodyDef.type = type;
    bodyDef.position.Set(toMeters(x), toMeters(y));

    return createBody(bodyDef);
}

void Physics::update(float deltaTime)
{
    world.Step(deltaTime, 8, 3);
}

void Physics::setUserData(b2Body* body, GameObject* object)
{
    if (!body) {
        return;
    }
    body->GetUserData().pointer = reinterpret_cast<uintptr_t>(object);
}

void Physics::addBoxFixture(b2Body* body, float width, float height, float density)
{
    if (!body) {
        return;
    }

    b2PolygonShape box;
    box.SetAsBox(toMeters(width) / 2.0f, toMeters(height) / 2.0f);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &box;
    fixtureDef.density = density;

    body->CreateFixture(&fixtureDef);
}

float Physics::toMeters(float pixels){
    return pixels / PIXELS_PER_METER;
}

float Physics::toPixels(float meters){
    return meters * PIXELS_PER_METER;
}

b2Body* Physics::createGameObjectBody(
    GameObject* object,
    b2BodyType type,
    float x,
    float y,
    float width,
    float height,
    float density)
{
	b2Body* body = createBody(type, x, y);
	setUserData(body, object);
	addBoxFixture(body, width, height, density);
	return body;
}

void Physics::setGravityScale(b2Body* body, float scale)
{
    if (!body) return;
    body->SetGravityScale(scale);
}

void Physics::applyForce(b2Body* body, float forceX, float forceY)
{
    if (!body) return;

    body->ApplyForceToCenter(
        b2Vec2(forceX, forceY),
        true
    );

}

void Physics::destroyBody(b2Body* body) {
    if (!body) return;
    world.DestroyBody(body);
}