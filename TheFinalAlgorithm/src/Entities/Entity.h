#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <string>

class Entity
{
protected:
	SDL_Renderer* renderer;   // renderer reference
	SDL_Texture* texture;     // sprite texture
	float x, y;               // position
	float width, height;        // size
	bool active;              // if entity is alive / visible

public:
	Entity(SDL_Renderer* renderer, const std::string& imagePath, float x, float y, float w = 0, float h = 0);
	virtual ~Entity();

	virtual void HandleInput(SDL_Event& e) {};
	virtual void Update() = 0;
	virtual void Render();

	// Basic utilities
	void SetPosition(float newX, float newY);
	void SetSize(float w, float h);
	void SetActive(bool state);
	bool IsActive() const { return active; }

	float GetX() const { return x; }
	float GetY() const { return y; }
	float GetWidth() const { return width; }
	float GetHeight() const { return height; }

	SDL_FRect GetRect() const;
	void SetTexture(SDL_Texture* newTexture);
};
