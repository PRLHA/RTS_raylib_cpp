#include "Flying_unit.h"

rmn::Flying_unit::Flying_unit()
{
}

rmn::Flying_unit::~Flying_unit()
{
}

rmn::Flying_unit* rmn::Flying_unit::Clone() const
{
	return new Flying_unit(*this);
}

std::vector<rmn::Vect2> rmn::Flying_unit::aquire_path(Vect2 pos_from, Vect2 pos_to)
{
	return std::vector<Vect2> {pos_to};
}