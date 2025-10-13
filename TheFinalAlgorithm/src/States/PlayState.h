#pragma once

#include "./State.h"
#include <SDL3/SDL_events.h>


class PlayState : public State
{
public:
	PlayState(Game* g) : State(g) {}

	void HandleInput(SDL_Event& e);
	void Update();
	void Render();
};