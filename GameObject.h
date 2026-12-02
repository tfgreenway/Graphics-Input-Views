#pragma once
#include <vector>
#include <memory>
#include "Component.h"
#include <type_traits>
#include <utility>
#include <box2d/box2d.h>

class b2Body;
class Physics;

class GameObject {
public:

    void setPhysicsBody(b2Body* body) {
        physicsBody = body;
    }

    b2Body* getPhysicsBody() const {
        return physicsBody;
    }


    // Add a component to the GameObject.
    template <typename T, typename... Args>
    void add(Args&&... args) {
        static_assert(std::is_base_of<Component, T>::value, "T must be derived from Component");
        components.push_back(std::make_unique<T>(*this, std::forward<Args>(args)...));
    }

    void addComponent(std::unique_ptr<Component> component) {
        components.push_back(std::move(component));
    }

    // Get a component by type as a raw pointer.
    template <typename T>
    T* get() {

        for (const auto& component : components) {
            T* ptr = dynamic_cast<T*>(component.get());
            if (ptr) {
                return ptr;
            }
        }
        return nullptr;
    }

    // Update all components.
    void update() {
        for (const auto& component : components) {
            component->update();
        }
    }

    // Draw all components.
    void draw() {
        for (const auto& component : components) {
            component->draw();
        }
    }

    void createPhysicsBody(
        Physics& physics,
        b2BodyType type,
        float x,
        float y,
        float width,
        float height,
        float density
    );


private:
    std::vector<std::unique_ptr<Component>> components;
    b2Body* physicsBody = nullptr;
};
