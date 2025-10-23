#include "Entity.h"
#include <SDL3/SDL_image.h>
#include "../Managers/AssetsManager.h"

Entity::Entity(SDL_Renderer* renderer, const std::string& imagePath, float x, float y, float w, float h)
	: renderer(renderer),
	texture(nullptr),
	x(x),
	y(y),
	width(0),
	height(0),
	active(true)
{
	if (imagePath.empty())
		return;

	// Load from AssetsManager instead of manual IMG_Load
	texture = AssetsManager::LoadTex(renderer, imagePath);
	if (!texture)
	{
		SDL_Log("[ERR] Failed to load texture: %s", imagePath.c_str());
		return;
	}

	// Query texture width/height if not provided
	float texW = 0;
	float texH = 0;

	SDL_GetTextureSize(texture, &texW, &texH);

	width = (w > 0) ? w : texW;
	height = (h > 0) ? h : texH;
}

Entity::~Entity()
{
	/*if (texture)
	{
		SDL_DestroyTexture(texture);
		texture = nullptr;
	}*/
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

void Entity::SetSize(float w, float h)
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
	return SDL_FRect{ x, y, width, height };
}

void Entity::SetTexture(SDL_Texture* newTexture)
{
	if (texture)
		SDL_DestroyTexture(texture);
	texture = newTexture;
}
