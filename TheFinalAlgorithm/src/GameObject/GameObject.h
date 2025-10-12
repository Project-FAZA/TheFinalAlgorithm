#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>

class GameObject
{
protected:
	GameObject* parent;
	SDL_Renderer* renderer;

public:
	GameObject(GameObject* p) : parent(p) {}
	GameObject(GameObject* p, SDL_Renderer* r) : parent(p), renderer(r) {}

	virtual void HandleInput(SDL_Event e) {}
	virtual void Update() = 0;
	virtual void Render() = 0;
};