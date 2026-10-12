#pragma once
#include "raylib.h"

namespace rmn
{

/// \brief statyczny Entity
class Beam
{
public:
	Beam();
	Beam(Color _bColor, double _dur, Vector2 _from = Vector2{0,0}, Vector2 _to = Vector2{0,0});
	~Beam();
	Beam* Clone();
	bool update();
	void setCoords(Vector2 _from = Vector2{0,0}, Vector2 _to = Vector2{0,0});
	void startTimer();
private:
	Color beamColor;
	double duration;
	double appeared_time;
	Vector2 pos_from;
	Vector2 pos_to;
};

}

