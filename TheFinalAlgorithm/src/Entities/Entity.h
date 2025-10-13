#pragma once
#include <SDL3/SDL.h>
#include <string>

class Entity
{
protected:
	SDL_Renderer* renderer;   // renderer reference
	SDL_Texture* texture;     // sprite texture
	float x, y;               // position
	int width, height;        // size
	bool active;              // if entity is alive / visible

public:
	Entity(SDL_Renderer* renderer, const std::string& imagePath, float x, float y, int w = 0, int h = 0);
	virtual ~Entity();

	virtual void Update() = 0;
	virtual void Render();

	// Basic utilities
	void SetPosition(float newX, float newY);
	void SetSize(int w, int h);
	void SetActive(bool state);
	bool IsActive() const { return active; }

	float GetX() const { return x; }
	float GetY() const { return y; }
	int GetWidth() const { return width; }
	int GetHeight() const { return height; }

	SDL_FRect GetRect() const;
	void SetTexture(SDL_Texture* newTexture);
};
