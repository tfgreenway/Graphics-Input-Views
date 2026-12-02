#pragma once
#include <box2d/box2d.h>
#include <iostream>

class GameObject;

class ContactListener : public b2ContactListener {
public:
    void BeginContact(b2Contact* contact) override {
        b2Body* bodyA = contact->GetFixtureA()->GetBody();
        b2Body* bodyB = contact->GetFixtureB()->GetBody();

        GameObject* objectA = reinterpret_cast<GameObject*>(
            bodyA->GetUserData().pointer
            );

        GameObject* objectB = reinterpret_cast<GameObject*>(
            bodyB->GetUserData().pointer
            );

        if (objectA || objectB) {
            std::cout << "Physics collision detected!" << std::endl;
        }
    }
};

class Physics {
public:
    Physics();
    b2Body* createBody(const b2BodyDef& bodyDef);
    void update(float deltaTime);
    void setUserData(b2Body* body, GameObject* object);
    void addBoxFixture(b2Body* body, float width, float height, float density);
    void setGravityScale(b2Body* body, float scale);
    b2Body* createBody(b2BodyType type, float x, float y);
    static constexpr float PIXELS_PER_METER = 32.0f;
    static float toMeters(float pixels);
    static float toPixels(float meters);
    void applyForce(b2Body* body, float forceX, float forceY);

    b2Body* createGameObjectBody(
        GameObject* object,
        b2BodyType type,
        float x,
        float y,
        float width,
        float height,
        float density
    );
    void destroyBody(b2Body* body);

private:
    ContactListener contactListener;
    b2World world;
};