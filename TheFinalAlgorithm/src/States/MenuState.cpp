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
			break;

		case SDL_SCANCODE_DOWN:
			std::cout << "Down arrow pressed!\n";
			break;

		case SDL_SCANCODE_ESCAPE:
			std::cout << "Escape pressed!\n";
			break;
		}
	}
}

void MenuState::Update()
{
}

void MenuState::Render()
{
}
