#pragma once

#include <SDL3//SDL_events.h>

class GameObject
{
protected:
	GameObject* parent;

public:
	GameObject(GameObject* p) : parent(p) {}

	virtual void HandleInput(SDL_Event e) {}
	virtual void Update() = 0;
	virtual void Render() = 0;
};