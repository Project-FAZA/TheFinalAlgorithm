#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_mixer.h>
#include <SDL3/SDL_ttf.h>
#include <SDL3/SDL_image.h>

#include "../States/State.h"

class Game
{
private:
	SDL_Window* window;
	SDL_Renderer* renderer;
	State* currentState;

public:
	static double fps;
	static double deltaTime;

	bool running;

	Game();
	~Game();

	void Update();
	void Render();

	SDL_Renderer* GetRenderer() { return renderer; }
	SDL_Window* GetWindow() { return window; }
	void ChangeState(State* s)
	{
		if (currentState) delete currentState;
		currentState = s;
	}
};