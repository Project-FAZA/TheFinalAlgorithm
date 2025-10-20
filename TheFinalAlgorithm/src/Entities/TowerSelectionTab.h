#pragma once
#include "../Globals.h"
#include "../Managers/UIManager.h"
#include "Entity.h"
#include <SDL3/SDL.h>

class TowerSelectionTab : public Entity
{
private:
	int* selectedTab;
	float tabSize = 64.0;
	int tabCount = 3;
	float spacing = 10.0;

public:
	TowerSelectionTab(int* selectedTab, SDL_Renderer* renderer)
		: Entity(renderer, "", 0, 0), selectedTab(selectedTab)
	{
		y = SCREEN_HEIGHT - tabSize;
	}

	void HandleInput(SDL_Event& e) override
	{
		if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT)
		{
			float mx = e.button.x;
			float my = e.button.y;

			float totalWidth = tabCount * tabSize + (tabCount - 1) * spacing;
			float startX = (SCREEN_WIDTH - totalWidth) / 2.0f; // center horizontally
			float startY = y;                                 // from Entity

			for (int i = 0; i < tabCount; i++)
			{
				float tx = startX + i * (tabSize + spacing);
				float ty = startY;

				if (mx >= tx && mx <= tx + tabSize &&
					my >= ty && my <= ty + tabSize)
				{
					*selectedTab = i;
				}
			}
		}
	}

	void Update() override
	{
		// Nothing yet
	}

	void Render() override
	{
		float totalWidth = tabCount * tabSize + (tabCount - 1) * spacing;
		float startX = (SCREEN_WIDTH - totalWidth) / 2.0f;
		float startY = y;

		//// Optional background bar
		//SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
		//SDL_FRect bar = { 0, startY - 8, (float)SCREEN_WIDTH, tabSize + 16 };
		//SDL_RenderFillRect(renderer, &bar);

		// Draw each tab
		for (int i = 0; i < tabCount; i++)
		{
			float tx = startX + i * (tabSize + spacing);
			float ty = startY;

			if (*selectedTab == i)
				SDL_SetRenderDrawColor(renderer, 200, 100, 100, 255); // selected
			else
				SDL_SetRenderDrawColor(renderer, 160, 160, 160, 255); // normal

			SDL_FRect rect = { tx, ty, tabSize, tabSize };
			SDL_RenderFillRect(renderer, &rect);

			SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
			SDL_RenderRect(renderer, &rect);
		}
	}
};
