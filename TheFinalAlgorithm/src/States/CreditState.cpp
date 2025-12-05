#include "CreditState.h"
#include "../Game/Game.h"
#include "../Managers/AssetsManager.h"
#include "../Managers/UIManager.h"
#include <iostream>
#include "MenuState.h"

#include "../Globals.h"


void CreditState::HandleInput(SDL_Event& e)
{
	if (e.type == SDL_EVENT_KEY_DOWN)
	{
		if (e.key.key == SDLK_ESCAPE)
		{
			this->game->ChangeState(new MenuState(this->game));
		}
	}
}

void CreditState::Update()
{
	if (isScrolling)
	{
		scrollY -= scrollSpeed * 0.020f; // Assuming ~60fps

		// Calculate total content height
		float totalContentHeight = (14 * 35) + 50 + 40 + (4 * 150) + 300 + 300;

		if (scrollY < -totalContentHeight)
		{
			scrollY = GlobalSettings::GetScreenHeight(); 
		}
	}
}

void CreditState::Render()
{
	static auto font = AssetsManager::LoadFont("DroplineRegular-Wpegz.otf", 30);
	static auto titleFont = AssetsManager::LoadFont("Freedom-10eM.ttf", 30);
	static auto nameFont = AssetsManager::LoadFont("PressStart2P-Regular.ttf", 18);
	static auto HeadFont = AssetsManager::LoadFont("Future Glitch.ttf", 100);
	static auto TeamFont = AssetsManager::LoadFont("Rockybilly.ttf", 50);

	SDL_Color c = { 255, 255, 255, 255 };
	static SDL_Color p = { 255, 0, 255, 255 };
	SDL_Color y = { 255, 215, 0, 255 };

	const char credits[][300] = {
		"CREDITS",
		"",
		"",
		"The Final Algorithm is more than a game -",
	"it's an exploration of artificial consciousness",
	"and the nature of free will in a digital age.",
	"",
	"As you exit the simulation, remember:",
	"the most complex algorithm of all is ",
	"The Human Mind.",
	"",
	"System shutdown initiated...",
	"",
	"Thank you for participating in the experiment." };

	char titles[][100] = {
		"Game Architecture and User Interface",
		"Game Architecture and Gameplay Design",
		"Image and Audio Integration",
	};
	char names[][50] = { "Fadil Faisal", "Ahmed Rashdi", "Zain-ul-Abideen" };
	char rollNums[][50] = { "24K-0635", "24K-0709", "24K-0818" };


	SDL_Renderer* renderer = this->game->GetRenderer();

	// Calculate positions with scrolling offset
	int startY = static_cast<int>(scrollY) + GlobalSettings::GetScreenHeight(); // Start below screen
	int lineHeight = 35;
	int sectionSpacing = 120;

	//UIManager::DrawText(this->game->GetRenderer(), HeadFont, "CREDITS", p, GlobalSettings::GetScreenWidth() / 2, 0);

	for (int i = 0; i < 14; i++)
	{
		int y = startY + lineHeight * i;
		// Only render if visible on screen (performance optimization)
		if (y > -50 && y < GlobalSettings::GetScreenHeight() + 50)
		{
			if (i == 0) UIManager::DrawText(renderer, HeadFont, credits[i], p, GlobalSettings::GetScreenWidth() / 2, y, true);
			else if (i == 9) UIManager::DrawText(renderer, font, credits[i], p, GlobalSettings::GetScreenWidth() / 2, y, true);
			else if (credits[i] != nullptr && credits[i][0] != '\0')
				UIManager::DrawText(renderer, font, credits[i], c, GlobalSettings::GetScreenWidth() / 2, y, true);
		}
	}

	// Team section
	int teamSectionStartY = startY + (14 * lineHeight) + sectionSpacing;

	if (teamSectionStartY > -50 && teamSectionStartY < GlobalSettings::GetScreenHeight() + 50)
	{
		UIManager::DrawText(renderer, TeamFont, "THE TEAM", p, GlobalSettings::GetScreenWidth() / 2, teamSectionStartY, true);
	}

	int teamMemberSpacing = 150;

	for (int i = 0; i < 3; i++)
	{
		int memberY = teamSectionStartY + 100 + (i * teamMemberSpacing);

		// Only render if visible on screen

			// Render title (role)
		UIManager::DrawText(renderer, titleFont, titles[i], y, GlobalSettings::GetScreenWidth() / 2, memberY, true);

		// Render name
		UIManager::DrawText(renderer, font, names[i], c, GlobalSettings::GetScreenWidth() / 2, memberY + 50, true);

		// Render roll number
		UIManager::DrawText(renderer, font, rollNums[i], c, GlobalSettings::GetScreenWidth() / 2, memberY + 100, true);

	}

	// Add instructions (static position at bottom)
	const char* instruction = "Press ESC to skip";
	UIManager::DrawText(renderer, nameFont, instruction, c, GlobalSettings::GetScreenWidth() / 2, GlobalSettings::GetScreenHeight() - 30, true);
}