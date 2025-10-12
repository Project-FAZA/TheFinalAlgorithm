#pragma once

#include "../GameObject/GameObject.h"
#include <SDL3/SDL.h>
#include <string>
#include <vector>


class MenuState : public GameObject
{
private:
	int selected = 0;
	std::vector<std::string> opts = { "Play", "Settings", "Quit" };

public:
	MenuState(GameObject* p, SDL_Renderer* renderer) : GameObject(p, renderer) {}

	void HandleInput(SDL_Event e);
	void Update();
	void Render();
};