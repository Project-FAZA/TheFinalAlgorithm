#include "MenuState.h"
#include "PlayState.h"
#include "../Game/Game.h"
#include <iostream>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include "../Entities/Entity.h"
#include "../Managers/UIManager.h"

void MenuState::HandleInput(SDL_Event& e)
{
	if (e.type == SDL_EVENT_KEY_DOWN)
	{
		// SDL_Log("Key Pressed: ");
		switch (e.key.scancode)
		{
		case SDL_SCANCODE_UP:
			SDL_Log("Up arrow pressed!\n");
			selected = (selected - 1 + opts.size()) % opts.size();
			break;

		case SDL_SCANCODE_DOWN:
			SDL_Log("Down arrow pressed!\n");
			selected = (selected + 1) % opts.size();
			break;

		case SDL_SCANCODE_ESCAPE:
			SDL_Log("Escape pressed!\n");
			SDL_Log("Current Selected: %s", opts[selected].c_str());
			break;

		case SDL_SCANCODE_RETURN:
			if (selected == 0)
			{
				this->game->ChangeState(new PlayState(this->game));
			}
			else if (selected == 3)
			{
				this->game->running = false;

			}
			break;
		}
	}
}

void MenuState::Update()
{
	float selectorTargetY = startY + selected * spacing;

	static bool initialized = false;

	if (!initialized)
	{
		selectorY = selectorTargetY;
		initialized = true;
	}

	// Smooth animation of selector Y position
	float lerpFactor = 0.3f; // smaller = smoother
	selectorY += (selectorTargetY - selectorY) * lerpFactor;
}

void DrawText(SDL_Renderer* renderer, TTF_Font* font, const char* text,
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

void MenuState::Render()
{
	static auto menuFont = TTF_OpenFont("Assets/Fonts/FutureGlitch/Future Glitch.ttf", 100);

	if (!menuFont)
	{
		SDL_Log("[ERR] Menu Font not found");
	}

	static auto font = TTF_OpenFont("Assets/Fonts/PS2P/PressStart2P-Regular.ttf", 40);

	if (!font)
	{
		SDL_Log("[ERR] Font not found");
	}

	static SDL_Color white = { 255, 255, 255, 255 };
	static SDL_Color green = { 255, 0, 150, 255 };
	static SDL_Color purple = { 255, 0, 255, 255 };

	UIManager::DrawText(this->game->GetRenderer(), menuFont, "THE FINAL ALGORITHM", purple, SCREEN_WIDTH / 2.0 - 525.0, 100);
	UIManager::DrawText(this->game->GetRenderer(), font, ">", green, SCREEN_WIDTH / 2.0 - 600, selectorY, false);

	for (int i = 0; i < opts.size(); i++)
	{
		UIManager::DrawText(this->game->GetRenderer(), font, opts[i].c_str(), (selected != i) ? white : green, SCREEN_WIDTH / 2 - 525, startY + i * spacing, false);
	}
}