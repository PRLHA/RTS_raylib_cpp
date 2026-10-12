#include "Renderer.h"
#include "Navigation_manager.h"
#include "Game_manager.h"
#include "raymath.h"

rmn::Renderer* rmn::Renderer::ms_instance{ nullptr };

rmn::Renderer::Renderer()
{
	draw_coords = false;
}

rmn::Renderer::~Renderer()
{
}

void rmn::Renderer::AddNewEntityToDrawList(std::weak_ptr<Entity> new_entity)
{
	active_entities.push_back(new_entity);
}

void rmn::Renderer::DrawGhost(std::string animation_to_draw, Vector2 position, int alpha)
{
	if (animations.find(animation_to_draw) == animations.end())
	{
		std::cout << "no anim found\n";
		return;
	}
	if(alpha > 255)
	{
		alpha = 255;
	}
	else if(alpha < 0)
	{
		alpha = 0;
	}
	Animation anim = animations[animation_to_draw];
	Rectangle box = Rectangle{position.x * tileWidth, position.y * tileWidth, (float)tileWidth, (float)tileWidth};
	DrawTexturePro(primaryAtlas, anim.primaryFrames[0].source, box, anim.primaryFrames[0].origin, 0,
		Color{255, 255, 255, (unsigned char)alpha});
}

void rmn::Renderer::UniversalDrawAnimationFrame(std::string animation_to_draw, Vector2 position, Vect2 direction, Color Tint, float anim_time, int anim_cond)
{
	int frame = (int)(anim_time + 0.5);
	if (animations.find(animation_to_draw) == animations.end())
	{
		std::cout << "no anim found\n";
		return;
	}
	int flip = 1;
	if(direction.x < 0)
	{
		flip = 1;
	}
	else if(direction.x > 0)
	{
		flip = -1;
	}
	else
	{
		if(direction.y > 0)
		{
			flip = -1;
		}
		else
		{
			flip = 1;
		}
	}
	Animation anim = animations[animation_to_draw];
	Rectangle box = Rectangle{position.x * tileWidth, position.y * tileWidth, (float)tileWidth, (float)tileWidth};
	Rectangle _srce;
	switch(anim.drawRoutine)
	{
		case DR_TERRAIN:{
			//std::cout << position.x << '\n' << position.y << '\n';
			DrawTexturePro(primaryAtlas, anim.primaryFrames[0].source, box, anim.primaryFrames[0].origin, 0, WHITE);
			break;
		}
		case DR_MOBILE_TINTED:{
			//std::cout << "drawing at" << position.x*tileWidth << ' ' << position.y*tileWidth << "\n";
			if(anim_cond == 0)
			{
				_srce = anim.primaryFrames[0].source;
				if(flip < 0)
				{
					_srce.width = - _srce.width;
				}
				DrawTexturePro(primaryAtlas, _srce, box, anim.primaryFrames[0].origin, 0, WHITE);
				_srce = anim.secondaryFrames[0].source;
				if(flip < 0)
				{
					_srce.width = - _srce.width;
				}
				DrawTexturePro(secondaryAtlas, _srce, box, anim.secondaryFrames[0].origin, 0, Tint);
			}
			else
			{
				frame %= anim.primaryFrames.size();
				_srce = anim.primaryFrames[frame].source;
				if(flip < 0)
				{
					_srce.width = - _srce.width;
				}
				DrawTexturePro(primaryAtlas, _srce, box, anim.primaryFrames[frame].origin, 0, WHITE);
				_srce = anim.secondaryFrames[frame].source;
				if(flip < 0)
				{
					_srce.width = - _srce.width;
				}
				DrawTexturePro(secondaryAtlas, _srce, box, anim.secondaryFrames[frame].origin, 0, Tint);
			}
			break;
		}
		case DR_STATIC_TINTED:{
			DrawTexturePro(primaryAtlas, anim.primaryFrames[0].source, box, anim.primaryFrames[0].origin, 0, WHITE);
			DrawTexturePro(secondaryAtlas, anim.secondaryFrames[0].source, box, anim.secondaryFrames[0].origin, 0, Tint);
			break;
		}
		case DR_STATIC_ANIMATED_TINTED:{
			frame %= anim.primaryFrames.size();
				_srce = anim.primaryFrames[frame].source;
				DrawTexturePro(primaryAtlas, _srce, box, anim.primaryFrames[frame].origin, 0, WHITE);
				_srce = anim.secondaryFrames[frame].source;
				DrawTexturePro(secondaryAtlas, _srce, box, anim.secondaryFrames[frame].origin, 0, Tint);
			break;
		}
		case DR_STATIC_2_BLOCK_TINTED:{
			DrawTexturePro(primaryAtlas, anim.primaryFrames[0].source, box, anim.primaryFrames[0].origin, 0, WHITE);
			DrawTexturePro(secondaryAtlas, anim.secondaryFrames[0].source, box, anim.secondaryFrames[0].origin, 0, Tint);
			box.x += tileWidth;
			DrawTexturePro(primaryAtlas, anim.primaryFrames[1].source, box, anim.primaryFrames[1].origin, 0, WHITE);
			DrawTexturePro(secondaryAtlas, anim.secondaryFrames[1].source, box, anim.secondaryFrames[1].origin, 0, Tint);
			break;
		}
		case DR_MOBILE_DEPLOYABLE_TINTED:{
			if(anim_cond == 0)
			{
				_srce = anim.primaryFrames[1].source;
				if(flip < 0)
				{
					_srce.width = - _srce.width;
				}
				DrawTexturePro(primaryAtlas, _srce, box, anim.primaryFrames[1].origin, 0, WHITE);
				_srce = anim.secondaryFrames[1].source;
				if(flip < 0)
				{
					_srce.width = - _srce.width;
				}
				DrawTexturePro(secondaryAtlas, _srce, box, anim.secondaryFrames[1].origin, 0, Tint);
			}
			else if(anim_cond == 1)
			{
				frame %= anim.primaryFrames.size()-1;
				frame += 1;
				_srce = anim.primaryFrames[frame].source;
				if(flip < 0)
				{
					_srce.width = - _srce.width;
				}
				DrawTexturePro(primaryAtlas, _srce, box, anim.primaryFrames[frame].origin, 0, WHITE);
				_srce = anim.secondaryFrames[frame].source;
				if(flip < 0)
				{
					_srce.width = - _srce.width;
				}
				DrawTexturePro(secondaryAtlas, _srce, box, anim.secondaryFrames[frame].origin, 0, Tint);
			}
			else if(anim_cond == 2)
			{
				_srce = anim.primaryFrames[0].source;
				if(flip < 0)
				{
					_srce.width = - _srce.width;
				}
				DrawTexturePro(primaryAtlas, _srce, box, anim.primaryFrames[0].origin, 0, WHITE);
				_srce = anim.secondaryFrames[0].source;
				if(flip < 0)
				{
					_srce.width = - _srce.width;
				}
				DrawTexturePro(secondaryAtlas, _srce, box, anim.secondaryFrames[0].origin, 0, Tint);
			}
			break;
		}
		default:{
			std::cout << "unknown DR\n" << anim.drawRoutine;
			break;
		}
	}
}

rmn::Renderer* rmn::Renderer::Instance()
{
	if (ms_instance == nullptr) {
		ms_instance = new rmn::Renderer{};
	}
	return ms_instance;
}

void rmn::Renderer::Setup(int _tileWidth)
{
	tileWidth = _tileWidth;
	map = Navigation_manager::Instance()->get_map(rows, cols);
	Resource_manager::Instance()->GetBothAtlases(primaryAtlas, secondaryAtlas);
	animations =  Resource_manager::Instance()->GetAnimationMap();
	//textureFloor = _floor;
	//textureRock = _rock;
}

void rmn::Renderer::SetTileWidth(int _tileWidth)
{
	tileWidth = _tileWidth;
}

void rmn::Renderer::Release()
{
	delete ms_instance;
	ms_instance = nullptr;
}

void rmn::Renderer::DrawEverything()
{
	DrawBackground();
	DrawUnits();
	DrawBeams();
}

void rmn::Renderer::DrawBackground()
{
	bool debugalternate = false;
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < cols; j++)
		{
			auto col = GREEN;
			if(debugalternate)
			{
				col = MAGENTA;
			}
			if (map[i][j] == (int)'.')
			{
				UniversalDrawAnimationFrame(textureFloor, {(float)j, (float)i}, Vect2::zeros());
				if(draw_coords)
				{
					DrawText(TextFormat("%i", j), tileWidth*j, i*tileWidth, 1, col);
					DrawText(TextFormat("%i", i), tileWidth*j, i*tileWidth+8, 1, BLUE);
				}
			}
			else
			{
				UniversalDrawAnimationFrame(textureRock, {(float)j, (float)i}, Vect2::zeros());
				if(draw_coords)
				{
					DrawText(TextFormat("%i%i", j, i), tileWidth*j, i*tileWidth, 1, col);
				}
			}
			debugalternate = !debugalternate;
		}
	}
}

void rmn::Renderer::DrawUnits()
{
	int entity_ptrs_to_delete = 0;
	
	for(auto& ent : active_entities)
	{
		if(ent.expired())
		{
			entity_ptrs_to_delete++;
			continue;
		}
		auto ptr = ent.lock();
		ptr->get_position();
		Vect2 vect = ptr->get_position();
		//vect *= 100;
		Vector2 vect2 = {(float)(vect.x), (float)(vect.y)};
		//std::cout << "draw ent at: " << (vect.x+0.5f)*tileWidth << ' ' << (vect.y+0.5f)*tileWidth << '\n';
		//cout << ptr->get_is_selected();
		if(ptr->get_is_selected())//wymaga dokladniejszego rozwiazania
		{
			//DrawCircle((vect2.x)*tileWidth+8, (vect2.y)*tileWidth+8, tileWidth*0.7f, Color{15, 120, 15, 120});
			float end_angle =  Remap(ptr->get_hp(), 0, ptr->get_max_hp(), 0, 360.0f);
			DrawCircleSector({(vect2.x)*tileWidth, (vect2.y)*tileWidth}, tileWidth*0.75f,
				-90.0f, -90 + end_angle, 15, Color{15, 120, 15, 120});   
		}
		
		int R, G, B;
		Game_manager::Instance()->get_player_color(R, G, B, ptr->owner_id);
		Color Tint {(unsigned char)R, (unsigned char)G, (unsigned char)B, 255};
		UniversalDrawAnimationFrame(ptr->get_my_anim(), vect2, ptr->get_direction(), Tint, ptr->get_anim_time(), ptr->get_anim_condition());
	}
	
	if(entity_ptrs_to_delete > 0)
	{
		for(int i = active_entities.size()-1; i >= 0; i--)
		{
			if(active_entities[i].expired())
			{
				active_entities.erase(active_entities.begin() + i);
				entity_ptrs_to_delete--;
			}
			if(entity_ptrs_to_delete == 0)
			{
				break;
			}
		}
	}
}

void rmn::Renderer::DrawBeams() //dziekuje stack overflow!
{
	for(auto it=active_beams.begin(); it!=active_beams.end(); )
	{
		if((*it)->update())
			it=active_beams.erase(it);
		else
			++it;
	}
}

void rmn::Renderer::Conjure_beam(Beam* spawned_beam_ptr, Vector2 _from, Vector2 _to)
{
	//std::cout << "FIRIN MUH LAZOR\n" << _from.x << ' ' << _from.y << '\t' << _to.x << ' ' << _to.y << '\n';
	Beam* _beam;
	_beam = spawned_beam_ptr->Clone();
	_beam->setCoords(_from, _to);
	_beam->startTimer();
	active_beams.push_back(_beam);
}

void rmn::Renderer::Conjure_beam(Beam* spawned_beam_ptr, Vect2 _from, Vect2 _to)
{
	Vector2 vf, vt;
	vf.x = _from.x * tileWidth;// + tileWidth/4.0f;
	vf.y = _from.y * tileWidth;// + tileWidth/4.0f;
	vt.x = _to.x * tileWidth;// + tileWidth/4.0f;
	vt.y = _to.y * tileWidth;// + tileWidth/4.0f;
	Conjure_beam(spawned_beam_ptr, vf, vt);
}

void rmn::Renderer::Set_draw_coords(bool var)
{
	draw_coords = var;
}

void rmn::Renderer::Set_draw_coords()
{
	draw_coords = !draw_coords;
}