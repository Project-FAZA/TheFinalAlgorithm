#include "Game.h"
#include "../States/MenuState.h"
#include "../Globals.h"
#include "../Managers/AssetsManager.h"
#include "../Managers//EffectsManager.h"
#include "../Managers/AudioManager.h"

//int TestAudio()
//{
//    m_pMixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
//    m_pMusicTrack = MIX_CreateTrack(m_pMixer);
//    m_pSoundTrack = MIX_CreateTrack(m_pMixer);
//}

double Game::fps = 0;
double Game::deltaTime = 0;

Game::Game()
{
	running = 1;

	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
	{
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL: %s", SDL_GetError());
		exit(1);
	}

	if (!MIX_Init())
	{
		SDL_Log("MIX_Init failed: %s", SDL_GetError());
	}

	AudioManager::Init();

	if (!TTF_Init())
	{
		SDL_Log("Couldn't initialize SDL_ttf: %s\n", SDL_GetError());
	}

	if (!SDL_CreateWindowAndRenderer("The Final Algorithm", GlobalSettings::GetScreenWidth(), GlobalSettings::GetScreenHeight(), 0, &window, &renderer))
	{
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't create window and renderer: %s", SDL_GetError());
		exit(1);
	}

	SDL_SetRenderVSync(renderer, 1);

	GlobalSettings::InitFullScreenResolution();

	EffectsManager::Init(renderer);
	SDL_Log("[START] Game has been started.");

	currentState = new MenuState(this);
}

Game::~Game()
{
	AssetsManager::Clear();
	EffectsManager::Clear();
	AudioManager::Shutdown();

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	delete currentState;
	SDL_Quit();
}

void Game::Update()
{
	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		if (event.type == SDL_EVENT_QUIT)
		{
			running = false;
		}

		currentState->HandleInput(event);
	}

	currentState->Update();
}

void Game::Render()
{

	SDL_SetRenderDrawColor(renderer, 3, 0, 15, 255);
	SDL_RenderClear(renderer);

	currentState->Render();

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderDebugText(renderer, 50, 50, std::to_string(fps).c_str());

	SDL_RenderPresent(renderer);
}