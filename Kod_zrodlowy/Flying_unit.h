#pragma once
#include "Unit.h"

namespace rmn
{

class Flying_unit : public Unit
{
	private:
		std::vector<Vect2> aquire_path(Vect2 pos_from, Vect2 pos_to);
public:
	Flying_unit();
	~Flying_unit();

	Flying_unit* Clone() const;
};

}

