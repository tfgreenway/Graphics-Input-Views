#pragma once
#include "Component.h"
#include "BodyComponent.h"
#include "Input.h"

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
	}

	void draw() override {}

	
};