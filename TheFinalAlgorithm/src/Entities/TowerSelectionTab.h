#pragma once

#include <iostream>
#include "../Globals.h"
#include "../Managers/UIManager.h"
#include "../Managers/AssetsManager.h"
#include "Grid.h"
#include "Entity.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>

class TowerSelectionTab : public Entity
{
private:
	int* selectedTab;
	float tabSize = 64.0;
	int tabCount = 4;
	float spacing = 2.0;

public:
	TowerSelectionTab(int* selectedTab, SDL_Renderer* renderer)
		: Entity(renderer, "", 0, 0), selectedTab(selectedTab)
	{
		float totalWidth = tabCount * tabSize + (tabCount - 1) * spacing;

		x = (GlobalSettings::GetScreenWidth() - totalWidth) / 2.0f;
		y = GlobalSettings::GetScreenHeight() - tabSize;
	}

	void HandleInput(SDL_Event& e) override
	{
		if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT)
		{
			float mx = e.button.x;
			float my = e.button.y;

			for (int i = 0; i < tabCount; i++)
			{
				float tx = x + i * (tabSize + spacing);
				float ty = y;

				if (mx >= tx && mx <= tx + tabSize &&
					my >= ty && my <= ty + tabSize)
				{
					*selectedTab = i;
				}
			}
		}
		else if (e.type == SDL_EVENT_KEY_DOWN)
		{
			int i = e.key.scancode - 30; // SDL_SCANCODE_1 = 30

			if (i >= 0 && i < tabCount) *selectedTab = i;
		}
	}

	void Update() override
	{
		// Nothing yet
	}

	void Render() override
	{
		static auto font = AssetsManager::LoadFont("PressStart2P-Regular.ttf", 13);
		static auto font2 = AssetsManager::LoadFont("PressStart2P-Regular.ttf", 16);
		const std::vector<std::string> tabNames = { "BSC", "ADV", "SNP", "BMB" };

		for (int i = 0; i < tabCount; i++)
		{
			float tx = x + i * (tabSize + spacing);
			float ty = y;

			if (*selectedTab == i)
				SDL_SetRenderDrawColor(renderer, 200, 100, 100, 255);
			else
				SDL_SetRenderDrawColor(renderer, 160, 160, 160, 255);

			SDL_FRect rect = { tx, ty, tabSize, tabSize };
			SDL_RenderFillRect(renderer, &rect);

			SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
			SDL_RenderRect(renderer, &rect);

			SDL_Color c = { 255, 255, 255, 255 };

			UIManager::DrawText(renderer, font, std::to_string(i + 1).c_str(), c, tx + tabSize - 15, ty + tabSize - 15);

			const std::string& name = tabNames[i];

			int textWidth = name.length() * 16;
			int textHeight = 16;

			float textX = tx + (tabSize - textWidth) / 2;
			float textY = ty + (tabSize - textHeight) / 2;
			UIManager::DrawText(renderer, font2, name.c_str(), c, textX, textY);

			float cost = Grid::CalcPrice(i);
			UIManager::DrawText(renderer, font, (std::to_string((int)cost) + "B").c_str(), c, tx + 5, ty + 5);
		}
	}
};
