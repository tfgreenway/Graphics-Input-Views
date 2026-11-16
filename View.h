#pragma once

class View {
public:
	View() : _x(0), _y(0) {}

	double x() const {
		return _x;
	}

	double y() const {
		return _y;
	}

	void setCenter(double x, double y) {
		_x = x;
		_y = y;
	}

private:
	double _x;
	double _y;

};