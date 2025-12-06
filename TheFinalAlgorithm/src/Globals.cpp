#include "Globals.h"
#include <SDL3/SDL_video.h>

int GlobalSettings::screenWidth = 1280;
int GlobalSettings::screenHeight = 720;

int GlobalSettings::fullScreenWidth = 0;
int GlobalSettings::fullScreenHeight = 0;

bool GlobalSettings::fullScreen = false;
bool GlobalSettings::usesMainBg = true;

int GlobalSettings::masterVolume = 100;  // 0 - 100
int GlobalSettings::musicVolume = 100;   // 0 - 100
int GlobalSettings::sfxVolume = 100;     // 0 - 100

int GlobalSettings::GetScreenWidth()
{
	return (!fullScreen || !GlobalSettings::fullScreenWidth || !GlobalSettings::fullScreenHeight) ? screenWidth : fullScreenWidth;
}

int GlobalSettings::GetScreenHeight()
{
	return (!fullScreen || !GlobalSettings::fullScreenWidth || !GlobalSettings::fullScreenHeight) ? screenHeight : fullScreenHeight;
}

void GlobalSettings::SetResolution(int w, int h)
{
	screenWidth = w;
	screenHeight = h;
}

void GlobalSettings::InitFullScreenResolution()
{
	auto mode = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay());

	GlobalSettings::fullScreenWidth = mode->w;
	GlobalSettings::fullScreenHeight = mode->h;
}