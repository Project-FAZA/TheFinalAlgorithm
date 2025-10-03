#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "Game/Game.h"

int main(int argc, char* argv[])
{
    Game* game = new Game();

    while (game->running)
    {
        game->Update();
        game->Render();

        SDL_Delay(16);
    }

    delete game;

    return 0;
}