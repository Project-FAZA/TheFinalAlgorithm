#pragma once

#include "./State.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>

class SettingsState : public State
{
public:
	SettingsState(Game* g) : State(g) {};

	void HandleInput(SDL_Event& e) override;
	void Update() override;

	void Render() override;
};