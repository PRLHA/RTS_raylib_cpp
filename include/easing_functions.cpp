#include "easing_functions.h"

float rmn::easeOutBounce(float x)
{
	float n1 = 7.5625f;
	float d1 = 2.75f;

	if (x < 1 / d1)
	{
		return n1 * x * x;
	}
	else if (x < 2 / d1)
	{
		x = x - 1.5f / d1;
		return n1 * (x) * x + 0.75f;
	}
	else if (x < 2.5 / d1)
	{
		x = x - 2.25 / d1;
		return n1 * x * x + 0.9375;
	}
	else
	{
		x = x - 2.625 / d1;
		return n1 * (x) * x + 0.984375;
	}
}

float rmn::easeInBounce(float x)
{
	return 1 - easeOutBounce(1 - x);
}

#include<cmath>

#ifndef PI
#define PI 3.1415926545f
#endif

float rmn::easeInBounce( float t, float frequency)
{
	t*=frequency;
	auto t1 = floor(t + 0.5f);
	auto a = pow(3, t1 - 1);
	
	return a * std::abs(sin(t*PI));//return pow( 2, 6 * (t1 - 1) ) * std::abs( sin( t1 * PI * 3.5 ) );
}

/*float rmn::easeOutBounce( float t )
{
	auto t1 = floor(t);
	return 1 - pow( 2, -6 * t1 ) * std::abs( cos( t1 * PI * 3.5 ) );
}*/