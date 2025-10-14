#pragma once

#include "./State.h"
#include <SDL3/SDL_events.h>
#include "../Globals.h"


class PlayState : public State
{
private:
	int offset = 150;
	int cellSize = 40;
	int gridCols = SCREEN_WIDTH / cellSize;
	int gridRows = 12;
public:
	PlayState(Game* g) : State(g) {}

	void HandleInput(SDL_Event& e);
	void Update();
	void Render();
};