#pragma once

#include "./State.h"
#include <SDL3/SDL_events.h>
#include "../Globals.h"
#include "../Entities/Tower.h"

class PlayState : public State
{
private:
	float offset = 150;
	float cellSize = 50;
	int gridCols = 15;
	int gridRows = 10;
	Tower* t;
public:
	PlayState(Game* g);

	void HandleInput(SDL_Event& e);
	void Update();
	void Render();
};