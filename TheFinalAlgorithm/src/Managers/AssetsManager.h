#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include <SDL3/SDL_image.h>

#include <iostream>
#include <unordered_map>
#include <string>

class AssetsManager
{
private:
	static std::unordered_map<std::string, TTF_Font*> fonts;
	static std::unordered_map<std::string, SDL_Texture*> textures;

public:
	static TTF_Font* LoadFont(const std::string& fontName, int size);

	static SDL_Texture* LoadTex(SDL_Renderer* renderer, const std::string& texName);

	static void Clear();
};

