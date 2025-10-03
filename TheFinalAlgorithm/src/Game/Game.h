#include <SDL3/SDL.h>

#pragma once
class Game
{
private:
	SDL_Window* window;
	SDL_Renderer* renderer;

public:
	bool running;

	Game();
	~Game();

	void Update();
	void Render();
};