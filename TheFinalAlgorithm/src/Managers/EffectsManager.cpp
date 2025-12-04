#include "EffectsManager.h"
#include <algorithm>
#include "AssetsManager.h"

SDL_Renderer* EffectsManager::renderer = nullptr;
std::vector<Effect*> EffectsManager::Effects;

void EffectsManager::Init(SDL_Renderer* r)
{
	renderer = r;
}

Effect* EffectsManager::Add(const std::string& name, float x, float y, float w, float h, int totalFrames, int duration)
{
	Effect* e = new Effect();
	e->name = name;
	e->x = x;
	e->y = y;
	e->w = w;
	e->h = h;
	e->totalFrames = totalFrames;
	e->duration = duration;
	e->lastTime = SDL_GetTicks();

	// Load frames: Effects/<name>/0.png ... N.png
	e->frames.reserve(totalFrames);

	for (int i = 0; i < totalFrames; i++)
	{
		std::string path = "Effects/" + name + "/" + std::to_string(i) + ".png";

		SDL_Texture* tex = AssetsManager::LoadTex(renderer, path);

		if (!tex)
		{
			std::cerr << "Failed to load Effect frame: " << path << "\n";
		}

		e->frames.push_back(tex);
	}

	Effects.push_back(e);
	return e;
}

void EffectsManager::UpdateAll()
{
	Uint32 now = SDL_GetTicks();

	for (auto* eff : Effects)
	{
		if (eff->finished) continue;

		if (now - eff->lastTime >= eff->duration)
		{
			eff->currentFrame++;
			eff->lastTime = now;

			if (eff->currentFrame >= eff->totalFrames)
			{
				eff->finished = true;
			}
		}
	}

	// Remove finished Effects
	Effects.erase(
		std::remove_if(Effects.begin(), Effects.end(),
			[](Effect* a)
			{
				if (a->finished)
				{
					for (auto* tex : a->frames)
						SDL_DestroyTexture(tex);
					delete a;
					return true;
				}
				return false;
			}),
		Effects.end());
}

void EffectsManager::RenderAll()
{
	for (auto* eff : Effects)
	{
		if (eff->finished) continue;

		SDL_Texture* frame = eff->frames[eff->currentFrame];
		if (!frame) continue;

		SDL_FRect dst{ eff->x, eff->y, eff->w, eff->h };
		SDL_RenderTexture(renderer, frame, nullptr, &dst);
	}
}

void EffectsManager::Clear()
{
	for (auto* a : Effects)
	{
		for (auto* tex : a->frames)
			SDL_DestroyTexture(tex);

		delete a;
	}
	Effects.clear();
}
