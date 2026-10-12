#include "Vect2.h"
#include <cmath>

using namespace rmn;

Vect2::Vect2()
{
	x = 0;
	y = 0;
}

Vect2::Vect2(int _x, int _y)
{
	x = _x;
	y = _y;
}

Vect2::Vect2(float _x, float _y)
{
	x = _x;
	y = _y;
}

Vect2::~Vect2()
{
}

float Vect2::magnitude() const
{
	return std::sqrt(x * x + y * y);
}

float Vect2::sqr_magnitude() const
{
	return x * x + y * y;
}


Vect2 Vect2::normalized() const
{
	float mag = magnitude();
	if (mag != 0) {
		return Vect2(x / mag, y / mag);
	}
	return Vect2(0, 0); // W przypadku wektora zerowego
}

Vect2 Vect2::ones()
{
	return Vect2(1, 1);
}

Vect2 Vect2::zeros()
{
	return Vect2(0, 0);
}

Vect2 Vect2::operator*(float scalar) const
{
	return Vect2(x * scalar, y * scalar);
}

Vect2& Vect2::operator*=(float scalar)
{
	x *= scalar;
	y *= scalar;
	return *this;
}

Vect2 operator*(float scalar, const Vect2& vec)
{
	return Vect2(vec.x * scalar, vec.y * scalar);
}

Vect2 Vect2::operator+(const Vect2& other) const
{
	return Vect2(x + other.x, y + other.y);
}

Vect2& Vect2::operator+=(const Vect2& other)
{
	x += other.x;
	y += other.y;
	return *this;
}

Vect2 Vect2::operator-(const Vect2& other) const
{
	return Vect2(x - other.x, y - other.y);
}

Vect2& Vect2::operator-=(const Vect2& other)
{
	x -= other.x;
	y -= other.y;
	return *this;
}

bool Vect2::operator==(const Vect2& other) const
{
	if(x == other.x && y == other.y)
	{
		return true;
	}
	return false;
}

bool Vect2::operator<(const Vect2& other) const
{
		if (x == other.x)
			return y < other.y;
		return x < other.x;
	}
/*
Vect2::operator*(const int & i)
{
	return Vect2(*i * x, *i * y);
}

Vect2::operator*(const float & f) -> Vect2
{
	return Vect2(*f * x, *f * y);
}*/
