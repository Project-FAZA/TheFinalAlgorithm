#pragma once
#include "SDL3/SDL.h"
#include <string>
#include <vector>

struct Effect
{
	int currentFrame = 0;
	int totalFrames = 0;
	Uint32 duration = 100;     // ms per frame
	Uint32 lastTime = 0;

	std::string name;

	float x = 0, y = 0, w = 0, h = 0;

	std::vector<SDL_Texture*> frames; // Loaded textures
	bool finished = false;
};

class EffectsManager
{
private:
	static SDL_Renderer* renderer;
	static std::vector<Effect*> Effects;

public:
	static void Init(SDL_Renderer* r);

	static void UpdateAll();
	static void RenderAll();

	static Effect* Add(const std::string& name, float x, float y, float w, float h, int totalFrames, int duration = 100);
	static void Clear();
};