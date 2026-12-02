#pragma once
#include "Component.h"
#include "BodyComponent.h"


class SlideComponent : public Component {
public:
    SlideComponent(GameObject& parent) : Component(parent) {
        speed = 5;
        leftx = 0;
        rightx = Engine::width;
    }

    SlideComponent(GameObject& parent, double speed) 
        : Component(parent), speed(speed){
        leftx = 0;
        rightx = Engine::width;
    }
    SlideComponent(GameObject& parent, double speed, int leftx, int rightx) 
        : Component(parent), speed(speed), leftx(leftx), rightx(rightx){}
    
    void update() override {
        auto body = parent().get<BodyComponent>();
		if (!body) return;
        //body->x()+=100*Engine::deltatime;
        if (body->x() > rightx) {
            goingRight = false;
        }
        if (body->x() < leftx) {
            goingRight = true;
        }


        if (goingRight) {
            body->vx() = speed;
        }
        else {
            body->vx() = -speed;
        }

        b2Body* physicsBody = parent().getPhysicsBody();
        if (physicsBody) {
            physicsBody->SetLinearVelocity(
                b2Vec2(
                    Physics::toMeters(body->vx()),
                    physicsBody->GetLinearVelocity().y
                )
            );
        }
    }

    void draw() override {}



private:
    double speed;
    bool goingRight{ true };
    int leftx;
    int rightx;
};