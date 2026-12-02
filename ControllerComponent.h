#pragma once
#include "Component.h"
#include "BodyComponent.h"
#include "Input.h"
#include "Physics.h"

class ControllerComponent : public Component {
public:
	ControllerComponent(GameObject& owner)
		: Component(owner) {
	}

	void update() override {
		BodyComponent* body = parent().get<BodyComponent>();
		if (body == nullptr) {
			return;
		}
		body->vx() = 0;
		body->vy() = 0;

		if (Input::isKeyDown(SDLK_w)) {
			body->vy() = -180;
		}

		if (Input::isKeyDown(SDLK_s)) {
			body->vy() = 180;
		}

		if (Input::isKeyDown(SDLK_a)) {
			body->vx() = -180;
		}

		if (Input::isKeyDown(SDLK_d)) {
			body->vx() = 180;
		}

		b2Body* physicsBody = parent().getPhysicsBody();

		if (physicsBody) {
					physicsBody->SetLinearVelocity(
						b2Vec2(Physics::toMeters(body->vx()),
							Physics::toMeters(body->vy()))
					);

					// SPACE applies force
					if (Input::isKeyDown(SDLK_SPACE)) {
						physicsBody->ApplyForceToCenter(
							b2Vec2(10.0f, 0.0f),
							true
						);
					}

					// Q and E control rotation
					if (Input::isKeyDown(SDLK_q)) {
						physicsBody->SetAngularVelocity(-2.0f);
					}

					if (Input::isKeyDown(SDLK_e)) {
						physicsBody->SetAngularVelocity(2.0f);
					}

					if (Input::isKeyDown(SDLK_r)) {
						physicsBody->SetAngularVelocity(0.0f);
					}
				}
			}
		
	

	void draw() override {}

	
};