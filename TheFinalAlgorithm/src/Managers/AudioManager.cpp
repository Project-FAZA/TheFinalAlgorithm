#include "AudioManager.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_mixer.h>

MIX_Mixer* AudioManager::mixer = nullptr;

MIX_Track* AudioManager::musicTrack = nullptr;
MIX_Track* AudioManager::sfxTrack = nullptr;

MIX_Audio* AudioManager::musicAudio = nullptr;

std::unordered_map<std::string, MIX_Audio*> AudioManager::sfx;

bool AudioManager::Init()
{
	mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
	if (!mixer)
	{
		SDL_Log("MIX_CreateMixerDevice failed: %s", SDL_GetError());
		return false;
	}

	musicTrack = MIX_CreateTrack(mixer);
	sfxTrack = MIX_CreateTrack(mixer);

	if (!musicTrack || !sfxTrack)
	{
		SDL_Log("Failed to create tracks: %s", SDL_GetError());
		return false;
	}

	return true;
}

bool AudioManager::LoadMusic(const std::string& name)
{
	std::string path = "Audio/Music/" + name;

	musicAudio = MIX_LoadAudio(mixer, path.c_str(), false);
	if (!musicAudio)
	{
		SDL_Log("Failed to load music '%s': %s", path.c_str(), SDL_GetError());
		return false;
	}

	MIX_SetTrackAudio(musicTrack, musicAudio);

	// Track keeps reference
	MIX_DestroyAudio(musicAudio);
	return true;
}

bool AudioManager::LoadSFX(const std::string& name)
{
	std::string path = "Audio/SFX/" + name;

	MIX_Audio* audio = MIX_LoadAudio(mixer, path.c_str(), true);
	if (!audio)
	{
		SDL_Log("Failed to load SFX '%s': %s", path.c_str(), SDL_GetError());
		return false;
	}

	sfx[name] = audio;
	return true;
}

void AudioManager::PlayMusic(bool loop)
{
	SDL_Log("Ran!");
	if (MIX_TrackPlaying(musicTrack))
		return;

	SDL_PropertiesID props = SDL_CreateProperties();
	SDL_SetNumberProperty(
		props,
		MIX_PROP_PLAY_LOOPS_NUMBER,
		loop ? -1 : 0
	);

	MIX_PlayTrack(musicTrack, props);
	SDL_DestroyProperties(props);
}

bool AudioManager::IsMusicPlaying()
{
	return MIX_TrackPlaying(musicTrack);
}

void AudioManager::PauseMusic()
{
	if (MIX_TrackPlaying(musicTrack))
		MIX_PauseTrack(musicTrack);
}

void AudioManager::ResumeMusic()
{
	if (MIX_TrackPaused(musicTrack))
		MIX_ResumeTrack(musicTrack);
}

void AudioManager::StopMusic()
{
	MIX_StopTrack(musicTrack, 0);
}

void AudioManager::PlaySFX(const std::string& name)
{
	auto it = sfx.find(name);

	// Lazy load if not found
	if (it == sfx.end())
	{
		if (!LoadSFX(name))
			return;

		it = sfx.find(name);
		if (it == sfx.end())
			return; // safety
	}

	MIX_SetTrackAudio(sfxTrack, it->second);
	MIX_PlayTrack(sfxTrack, 0);
}

void AudioManager::Shutdown()
{
	for (auto& pair : sfx)
		MIX_DestroyAudio(pair.second);

	sfx.clear();

	if (musicTrack) MIX_DestroyTrack(musicTrack);
	if (sfxTrack)   MIX_DestroyTrack(sfxTrack);

	musicTrack = nullptr;
	sfxTrack = nullptr;

	if (mixer) MIX_DestroyMixer(mixer);
	mixer = nullptr;

	MIX_Quit();
}
