#pragma once

#include "Component.h"
#include "BodyComponent.h"
#include "Physics.h"

class BobComponent : public Component {
public:
    BobComponent(GameObject& parent) : Component(parent) {
    }

    void update() override {
        auto body = parent().get<BodyComponent>();
        if (!body) return;

        if (body->y() >= bottomY) {
            goingDown = false;
        }

        if (body->y() <= topY) {
            goingDown = true;
        }

        if (goingDown) {
            body->vy() = speed;
        }
        else {
            body->vy() = -speed;
        }

        b2Body* physicsBody = parent().getPhysicsBody();

        if (physicsBody) {
            physicsBody->SetLinearVelocity(
                b2Vec2(
                    physicsBody->GetLinearVelocity().x,
                    Physics::toMeters(body->vy())
                )
            );
        }
    }

    void draw() override {}

    double speed = 2;
    bool goingDown = true;

    double topY = 100;
    double bottomY = 400;
};