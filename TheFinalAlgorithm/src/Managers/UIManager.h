#pragma once
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>

class UIManager
{
public:
	static void DrawSquare(SDL_Renderer* r, float x1, float y1, float x2, float y2, SDL_Color c)
	{
		// Ensure x1 < x2 and y1 < y2 for safety
		if (x2 < x1) std::swap(x1, x2);
		if (y2 < y1) std::swap(y1, y2);

		SDL_FRect rect;
		rect.x = x1;
		rect.y = y1;
		rect.w = x2 - x1;
		rect.h = y2 - y1;

		SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
		SDL_RenderFillRect(r, &rect);
	}

	static void DrawText(SDL_Renderer* renderer, TTF_Font* font, const char* text,
		SDL_Color color, float x, float y, bool center = false)
	{
		if (!renderer || !font || !text) return;

		SDL_Surface* surface = TTF_RenderText_Solid(font, text, 0, color);
		if (!surface)
		{
			SDL_Log("[ERR] Failed to render text surface: %s", SDL_GetError());
			return;
		}

		SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
		if (!texture)
		{
			SDL_Log("[ERR] Failed to create texture from surface: %s", SDL_GetError());
			SDL_DestroySurface(surface);
			return;
		}

		float w, h;
		SDL_GetTextureSize(texture, &w, &h);

		SDL_FRect dst;
		if (center)
			dst = { x - w / 2.0f, y - h / 2.0f, w, h };
		else
			dst = { x, y, w, h };

		SDL_RenderTexture(renderer, texture, nullptr, &dst);

		SDL_DestroySurface(surface);
		SDL_DestroyTexture(texture);
	}
};