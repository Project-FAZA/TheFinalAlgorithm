#pragma once

#include "State.h"
#include <SDL3/SDL_events.h>

class GameOverState : public State
{
public:
	GameOverState(Game* g);

	void HandleInput(SDL_Event& e) override;
	void Update() override;
	void Render() override;
};
