#pragma once
#include <functional>

namespace rmn
{

/// \brief wektor 2d
class Vect2
{
public:
	Vect2();
	Vect2(int _x, int _y);
	Vect2(float _x, float _y);
	~Vect2();
	float x;
	float y;
    float magnitude() const;
    float sqr_magnitude() const;
    Vect2 normalized() const;

    // Statyczne metody tworz¹ce wektory 1, 1 i 0, 0
    static Vect2 ones();
    static Vect2 zeros();
	
	Vect2 operator*(float scalar) const;
	Vect2& operator*=(float scalar);
	
	    
	Vect2 operator+(const Vect2& other) const;
    Vect2& operator+=(const Vect2& other);
	
	Vect2 operator-(const Vect2& other) const;
    Vect2& operator-=(const Vect2& other);
	
	bool operator==(const Vect2& other) const;
	
	bool operator<(const Vect2& other) const;
    
	//int operator* (const Vect2& v2);
	//Vect2 operator+(const Vect2 & v2) const;
	//Vect2 operator-(const Vect2 & v2) const;
	//Vect2 operator*(const int & i) const;
	//Vect2 operator/(const int & i) const;
	//Vect2 operator*(const float & f) const;
	//Vect2 operator/(const float & f) const;
	//Vect2 operator*(const int & i) const;
	//Vect2 operator/(const int & i) const;
};

Vect2 operator*(float scalar, const Vect2& vec);

}

namespace std {
	template<>
	struct hash<rmn::Vect2>
	{
		std::size_t operator()(const rmn::Vect2& vect) const
		{
			return std::hash<float>()(vect.x) ^ (std::hash<float>()(vect.y) << 1);
		}
	};
}