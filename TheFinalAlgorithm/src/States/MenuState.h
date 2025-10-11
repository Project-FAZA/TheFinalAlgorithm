#pragma once

#include "../GameObject/GameObject.h"
#include <string>


class MenuState : public GameObject
{
private:
	int selected = 0;
	std::string opts[3] = { "Play", "Settings", "Quit" };

public:
	MenuState(GameObject* p) : GameObject(p) {}

	void HandleInput(SDL_Event e);
	void Update();
	void Render();
};