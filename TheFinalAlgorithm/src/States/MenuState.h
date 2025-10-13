#pragma once

#include <string>
#include <vector>

#include <SDL3/SDL_events.h>
#include "./State.h"


class MenuState : public State
{
private:
	int selected = 0;
	std::vector<std::string> opts = { "Play", "Settings", "Quit" };
	int selectorY = 0;

public:
	MenuState(Game* g) : State(g) {}

	void HandleInput(SDL_Event& e);
	void Update();
	void Render();
};