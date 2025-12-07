#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_mixer.h>

#include <string>
#include <unordered_map>

class AudioManager
{
public:
	static bool Init();
	static void Shutdown();

	// Loading
	static bool LoadMusic(const std::string& name);
	static bool LoadSFX(const std::string& name);

	// Music controls
	static void PlayMusic(bool loop);
	static bool IsMusicPlaying();
	static void PauseMusic();
	static void ResumeMusic();
	static void StopMusic();

	// Sound effects
	static void PlaySFX(const std::string& name);

private:
	static MIX_Mixer* mixer;

	static MIX_Track* musicTrack;
	static MIX_Track* sfxTrack;

	static MIX_Audio* musicAudio;
	static std::unordered_map<std::string, MIX_Audio*> sfx;
};
