#include "MenuState.h"
#include <iostream>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL.h>

void MenuState::HandleInput(SDL_Event e)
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
		}
	}
}

void MenuState::Update()
{
}

void MenuState::Render()
{
	for (int i = 0; i < opts.size(); i++)
	{
		SDL_Log("%s%s", (selected == i) ? "> " : "", opts[i].c_str());
	}
	system("cls");
}
