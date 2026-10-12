#pragma once

#include <memory>
#include "Vect2.h"

#include "Entity_fwd.h"
#include "Entity.h" //long live the spaghetti

namespace rmn
{

class Order
{
public:
	Order();
	~Order();
	
	enum ORDER_TYPE
	{
		MOVE, ATTACK, A_MOVE, HALT, NO_ORDERS
	};
	
	Order(ORDER_TYPE _type, Vect2 _pos, std::weak_ptr<Entity> _target);
	
	ORDER_TYPE type;
	
	Vect2 position;
	std::weak_ptr<Entity> target;
	int additional_info;
};

}

