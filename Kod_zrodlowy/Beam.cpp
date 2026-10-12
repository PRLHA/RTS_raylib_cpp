#include "Beam.h"
#include "easing_functions.h"

rmn::Beam::Beam()
{
	appeared_time = GetTime();
	beamColor = RED;
	duration = 5.0f;
}

rmn::Beam::Beam(Color _bColor, double _dur, Vector2 _from, Vector2 _to)
{
	pos_from = _from;
	pos_to = _to;
	appeared_time = GetTime();
	beamColor = _bColor;
	duration = _dur;
	if(_dur == 0) //JESLI LASER ROZOWY I NIE ZNIKA, ZNACZY MASZ ERROR
	{
		duration = 50.0f;
		beamColor = MAGENTA;
		pos_from = Vector2{50, 50};
		pos_to = Vector2{250, 250};
	}
}

void rmn::Beam::setCoords(Vector2 _from, Vector2 _to)
{
	pos_from = _from;
	pos_to = _to;
}

void rmn::Beam::startTimer()
{
	appeared_time = GetTime();
}

rmn::Beam::~Beam()
{
}

rmn::Beam* rmn::Beam::Clone()
{
	return new Beam(*this);
}

bool rmn::Beam::update()//OPTIMIZE THAT
{
	if(GetTime() > appeared_time+duration)
	{
		return true;
	}
	unsigned char alpha = 255 - 255*easeInBounce((GetTime() - appeared_time)/duration);
	beamColor.a = alpha;
	//std::cout << 255 - 255*easeInBounce((GetTime() - appeared_time)/duration) << '\n';
	DrawLineEx(pos_from, pos_to, 6.0f, beamColor);
	//DrawLineEx(Vector2{50, 50}, Vector2{250, 250}, 1.0f, Color{255, 255, 255, alpha});  
	return false;
}