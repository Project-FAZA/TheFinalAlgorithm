#pragma once

#include "./State.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>

class CreditState : public State
{
	 private:
   float scrollY;
     float scrollSpeed;
     bool isScrolling;
public:
	CreditState(Game* game) : State(game), scrollY(0), scrollSpeed(50.0f), isScrolling(true) {};

	void HandleInput(SDL_Event& e) override;
	void Update() override;

	void Render() override;
};