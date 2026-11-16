#pragma once
#include "Component.h"
#include "Time.h"

class BodyComponent : public Component {
public:
    BodyComponent(GameObject& owner, double x, double y)
        : Component(owner), _x(x), _y(y), _vx(0), _vy(0), _angle(0) {
    }

    double& x() { return _x; }
    double& y() { return _y; }
    double& vx() { return _vx; }
    double& vy() { return _vy; }
    double& angle() { return _angle; }

    void draw () override {
        this->parent();
    }
    void update () override {
		_x += _vx * Time::deltaTime;
		_y += _vy * Time::deltaTime;
    }


private:
    double _x, _y;
    double _vx, _vy;
    double _angle;
};
