#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_mixer.h>
#include <SDL3/SDL_ttf.h>

#include "../States/State.h"

class Game
{
private:
	SDL_Window* window;
	SDL_Renderer* renderer;
	State* currentState;

public:
	bool running;

	Game();
	~Game();

	void Update();
	void Render();

	SDL_Renderer* GetRenderer() { return renderer; }
};