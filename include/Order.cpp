#include "Order.h"

rmn::Order::Order()
{
}

rmn::Order::Order(ORDER_TYPE _type, Vect2 _pos, std::weak_ptr<Entity> _target)
{
	type = _type;
	position = _pos;
	target = _target;
}

rmn::Order::~Order()
{
}

