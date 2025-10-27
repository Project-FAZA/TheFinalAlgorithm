#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>
#include "Game/Game.h"

int main(int argc, char* argv[])
{
	SDL_Log("[THE FINAL ALGORITHM] Launching...");
	Game* game = new Game();

	const int targetFPS = 60;
	const Uint32 frameDelay = 1000 / targetFPS;

	Uint32 lastTime = SDL_GetTicks();
	int frameCount = 0;
	float fps = 0.0f;

	while (game->running)
	{
		Uint32 frameStart = SDL_GetTicks();

		game->Update();
		game->Render();

		// --- Frame cap ---
		Uint32 frameTime = SDL_GetTicks() - frameStart;
		if (frameTime < frameDelay)
			SDL_Delay(frameDelay - frameTime);

		// --- FPS calculation ---
		frameCount++;
		Uint32 currentTime = SDL_GetTicks();
		if (currentTime - lastTime >= 1000) // every second
		{
			fps = frameCount * 1000.0f / (currentTime - lastTime);
			std::cout << "FPS: " << fps << std::endl;

			frameCount = 0;
			lastTime = currentTime;

			Game::fps = fps;
		}
	}

	delete game;

	return 0;
}