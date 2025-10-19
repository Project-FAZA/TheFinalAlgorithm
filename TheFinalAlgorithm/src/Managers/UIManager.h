#pragma once
#include <iostream>
#include <SDL3/SDL_render.h>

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
};