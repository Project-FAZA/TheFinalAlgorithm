#include "AssetsManager.h"

std::unordered_map<std::string, TTF_Font*> AssetsManager::fonts;
std::unordered_map<std::string, SDL_Texture*> AssetsManager::textures;

TTF_Font* AssetsManager::LoadFont(const std::string& fontName, int size)
{
	std::string key = fontName + "#" + std::to_string(size);

	if (textures.find(key) != textures.end())
		return fonts[key];

	std::string path = "Assets/Fonts/" + fontName;
	TTF_Font* font = TTF_OpenFont(path.c_str(), size);

	if (font)
		fonts[key] = font;
	else
		SDL_Log("Failed to load font %s: %s", path.c_str(), SDL_GetError());
	return font;
}

SDL_Texture* AssetsManager::LoadTex(SDL_Renderer* renderer, const std::string& texName)
{
	if (textures.find(texName) != textures.end())
		return textures[texName];

	std::string path = "Assets/Images/" + texName;

	SDL_Surface* sur = IMG_Load(path.c_str());

	if (!sur)
	{
		SDL_Log("Failed to load image %s: %s", path.c_str(), SDL_GetError());
		return nullptr;
	}

	SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, sur);
	SDL_DestroySurface(sur);

	if (!tex)
	{
		SDL_Log("Failed to create texture from %s: %s", path.c_str(), SDL_GetError());
		return nullptr;
	}

	textures[texName] = tex;

	std::string log = "[DEBUG] Tex Count: " + std::to_string(textures.size());
	SDL_Log(log.c_str());
	return tex;
}

void AssetsManager::Clear()
{
	for (auto& f : fonts)
		TTF_CloseFont(f.second);

	int x = fonts.size();
	fonts.clear();

	SDL_Log("[CLEANUP] Cleared %d Fonts", x);

	for (auto& t : textures)
		SDL_DestroyTexture(t.second);

	x = textures.size();
	textures.clear();

	SDL_Log("[CLEANUP] Cleared %d Textures", x);
}
