#pragma once
#include <SDL3/SDL_ttf.h>
#include <string>

class AssetsManager
{
public: // Incomplete
	static TTF_Font* LoadFont(std::string fontName, int size)
	{
		std::string path = "Assets/Fonts/" + fontName + ".ttf";
		return TTF_OpenFont(path.c_str(), size);
	}
	static SDL_Texture* LoadTex(std::string texName)
	{
		std::string path = "Assets/Images/" + texName + ".ttf";
		return nullptr;
	}

	static void Clear()
	{
		// ...
	}
};