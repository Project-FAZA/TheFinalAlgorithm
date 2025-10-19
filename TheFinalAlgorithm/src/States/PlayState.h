#pragma once

#include "./State.h"
#include <SDL3/SDL_events.h>
#include "../Globals.h"
#include "../Entities/Tower.h"

class PlayState : public State
{
private:
	int offset = 150;
	int cellSize = 50;
	int gridCols = SCREEN_WIDTH / cellSize;
	int gridRows = 10;
	Tower* t;
public:
	PlayState(Game* g);

	void HandleInput(SDL_Event& e);
	void Update();
	void Render();
};