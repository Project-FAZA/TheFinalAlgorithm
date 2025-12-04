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
	Effect* a = new Effect();
	a->name = name;
	a->x = x;
	a->y = y;
	a->w = w;
	a->h = h;
	a->totalFrames = totalFrames;
	a->duration = duration;
	a->lastTime = SDL_GetTicks();

	// Load frames: Effects/<name>/0.png ... N.png
	a->frames.reserve(totalFrames);

	for (int i = 0; i < totalFrames; i++)
	{
		std::string path = "Effects/" + name + "/" + std::to_string(i) + ".png";

		SDL_Texture* tex = AssetsManager::LoadTex(renderer, path);

		if (!tex)
		{
			std::cerr << "Failed to load Effect frame: " << path << "\n";
		}

		a->frames.push_back(tex);
	}

	Effects.push_back(a);
	return a;
}

void EffectsManager::UpdateAll()
{
	Uint32 now = SDL_GetTicks();

	for (auto* anim : Effects)
	{
		if (anim->finished) continue;

		if (now - anim->lastTime >= anim->duration)
		{
			anim->currentFrame++;
			anim->lastTime = now;

			if (anim->currentFrame >= anim->totalFrames)
			{
				anim->finished = true;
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
	for (auto* anim : Effects)
	{
		if (anim->finished) continue;

		SDL_Texture* frame = anim->frames[anim->currentFrame];
		if (!frame) continue;

		SDL_FRect dst{ anim->x, anim->y, anim->w, anim->h };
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
