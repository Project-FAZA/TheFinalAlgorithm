#pragma once

#include <string>
#include <vector>

#include <SDL3/SDL_events.h>
#include "./State.h"
#include "../Globals.h"


class MenuState : public State
{
private:
	int selected = 0;
	std::vector<std::string> opts = { "Play", "Settings","Credits", "Quit" };
	float selectorY = 0;

	float spacing = 100;
	float totalHeight = (float)opts.size() * spacing;
	float startY = (GlobalSettings::GetScreenHeight() / 2) - (totalHeight / 2) + 100;

public:
	MenuState(Game* g) : State(g) {}

	void HandleInput(SDL_Event& e) override;
	void Update() override;
	void Render() override;
};