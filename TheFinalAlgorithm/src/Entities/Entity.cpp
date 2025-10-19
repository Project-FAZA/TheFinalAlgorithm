#include "Entity.h"

Entity::Entity(SDL_Renderer* renderer, const std::string& imagePath, float x, float y, float w, float h)
	: renderer(renderer),
	texture(nullptr),
	x(x),
	y(y),
	width(0),
	height(0),
	active(true)
{
	if (imagePath.empty()) return;

	// Load image as surface
	SDL_Surface* surface = SDL_LoadBMP(imagePath.c_str());
	if (!surface)
	{
		SDL_Log("[ERR] Failed to load image: %s", SDL_GetError());
		return;
	}

	// Create texture
	texture = SDL_CreateTextureFromSurface(renderer, surface);
	if (!texture)
	{
		SDL_Log("[ERR] Failed to create texture: %s", SDL_GetError());
		SDL_DestroySurface(surface);
		return;
	}

	// Store texture dimensions
	width = w ? w : surface->w;
	height = h ? h : surface->h;

	SDL_DestroySurface(surface);
}

Entity::~Entity()
{
	if (texture)
	{
		SDL_DestroyTexture(texture);
		texture = nullptr;
	}
}

void Entity::Render()
{
	if (!texture || !active) return;

	SDL_FRect dst = GetRect();
	SDL_RenderTexture(renderer, texture, nullptr, &dst);
}

void Entity::SetPosition(float newX, float newY)
{
	x = newX;
	y = newY;
}

void Entity::SetSize(int w, int h)
{
	width = w;
	height = h;
}

void Entity::SetActive(bool state)
{
	active = state;
}

SDL_FRect Entity::GetRect() const
{
	return SDL_FRect{ x, y, static_cast<float>(width), static_cast<float>(height) };
}

void Entity::SetTexture(SDL_Texture* newTexture)
{
	if (texture)
		SDL_DestroyTexture(texture);
	texture = newTexture;
}
