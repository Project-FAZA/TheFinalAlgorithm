#pragma once

#include "../GameObject/GameObject.h"
#include <string>
#include <vector>


class MenuState : public GameObject
{
private:
	int selected = 0;
	std::vector<std::string> opts = { "Play", "Settings", "Quit" };

public:
	MenuState(GameObject* p) : GameObject(p) {}

	void HandleInput(SDL_Event e);
	void Update();
	void Render();
};