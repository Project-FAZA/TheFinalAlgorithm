#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_mixer.h>
#include <SDL3/SDL_ttf.h>

#include "../GameObject/GameObject.h"

class Game : public GameObject
{
private:
	SDL_Window* window;
	SDL_Renderer* renderer;
	GameObject* currentState;

public:
	bool running;

	Game();
	~Game();

	void Update();
	void Render();
};