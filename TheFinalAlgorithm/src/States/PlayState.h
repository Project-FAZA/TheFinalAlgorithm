#pragma once

#include "./State.h"
#include <SDL3/SDL_events.h>
#include "../Globals.h"
#include "../Entities/Tower.h"
#include "../Game/Game.h"

class PlayState : public State
{
private:
	int offset = 150;
	int cellSize = 50;
	int gridCols = SCREEN_WIDTH / cellSize;
	int gridRows = 10;
	Tower* t ;
public:
	PlayState(Game* g) : State(g) {
		t = new Tower(g->GetRenderer(), 2, 3);
	
	}

	void HandleInput(SDL_Event& e);
	void Update();
	void Render();
};