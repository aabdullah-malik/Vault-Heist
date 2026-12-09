#pragma once

#include <SFML/Audio.hpp>
#include <string>
#include <iostream>

// Owns the music streams and short sound buffers for the lifetime of the game.
// No global audio objects, and no new .cpp file needs to be added to the project.
class AudioManager
{
public:
	static const int BUTTON_CLICK = 0;
	static const int CHEST_HOVER = 1;
	static const int CHEST_OPENING = 2;
	static const int ALARM = 3;
	static const int VICTORY = 4;
	static const int DEFEAT = 5;
	static const int EFFECT_COUNT = 6;

private:
	sf::Music background;
	sf::Music endlessTimer;
	sf::SoundBuffer buffers[EFFECT_COUNT];
	sf::Sound* sounds[EFFECT_COUNT];
	std::string activeTrack;
	bool timerAvailable = false;
	float musicVolume = 28.0f;
	float effectsVolume = 65.0f;
	bool muted = false;

public:
	AudioManager()
	{
		const char* names[EFFECT_COUNT] = {
			"button-click", "chest-hover", "chest-opening", "alarm", "victory", "defeat"
		};
		for (int i = 0; i < EFFECT_COUNT; ++i)
		{
			sounds[i] = NULL;
			std::string path = std::string("assets/music/") + names[i] + ".ogg";
			if (buffers[i].loadFromFile(path))
			{
				sounds[i] = new sf::Sound(buffers[i]);
				if (i == CHEST_HOVER)
				{
					sounds[i]->setVolume(30.0f);
				}
				else
				{
					sounds[i]->setVolume(effectsVolume);
				}
			}
			else
			{
				std::cerr << "Audio: missing " << path << '\n';
			}
		}
		timerAvailable = endlessTimer.openFromFile("assets/music/endless-timer.ogg");
		if (timerAvailable)
		{
			endlessTimer.setLooping(false);
			endlessTimer.setVolume(effectsVolume);
		}
	}

	~AudioManager()
	{
		for (int i = 0; i < EFFECT_COUNT; i++)
		{
			delete sounds[i];
		}
	}

	// Sets the music volume (clamped to 0 - 100); muted keeps the music silent
	void setMusicVolume(float value)
	{
		if (value < 0)
		{
			musicVolume = 0;
		}
		else if (value > 100)
		{
			musicVolume = 100;
		}
		else
		{
			musicVolume = value;
		}

		if (muted)
		{
			background.setVolume(0.0f);
		}
		else
		{
			background.setVolume(musicVolume);
		}
	}

	// Sets the effects volume (clamped to 0 - 100); chest hover plays at 46% of it
	void setEffectsVolume(float value)
	{
		if (value < 0)
		{
			effectsVolume = 0;
		}
		else if (value > 100)
		{
			effectsVolume = 100;
		}
		else
		{
			effectsVolume = value;
		}

		for (int i = 0; i < EFFECT_COUNT; ++i)
		{
			if (sounds[i])
			{
				if (muted)
				{
					sounds[i]->setVolume(0.0f);
				}
				else if (i == CHEST_HOVER)
				{
					sounds[i]->setVolume(effectsVolume * 0.46f);
				}
				else
				{
					sounds[i]->setVolume(effectsVolume);
				}
			}
		}

		if (muted)
		{
			endlessTimer.setVolume(0.0f);
		}
		else
		{
			endlessTimer.setVolume(effectsVolume);
		}
	}

	// Turns all audio on or off, keeping the chosen volumes
	void setMuted(bool value)
	{
		muted = value;
		setMusicVolume(musicVolume);
		setEffectsVolume(effectsVolume);
	}

	// Music volume, 0 - 100
	float getMusicVolume() const
	{
		return musicVolume;
	}

	// Effects volume, 0 - 100
	float getEffectsVolume() const
	{
		return effectsVolume;
	}

	// True if all audio is muted
	bool isMuted() const
	{
		return muted;
	}

	void playMusic(const std::string& track)
	{
		if (activeTrack == track)
		{
			return; // Do not restart music when moving between levels of the same act.
		}
		background.stop();
		activeTrack = track;
		if (background.openFromFile("assets/music/" + track + ".ogg"))
		{
			background.setLooping(true);
			if (muted)
			{
				background.setVolume(0.0f);
			}
			else
			{
				background.setVolume(musicVolume);
			}
			background.play();
		}
		else
		{
			std::cerr << "Audio: missing background track " << track << '\n';
		}
	}

	void play(int effect)
	{
		if (effect >= 0 && effect < EFFECT_COUNT && sounds[effect] != NULL)
		{
			// Re-trigger a short effect without stacking overlapping copies of itself.
			sounds[effect]->stop();
			sounds[effect]->play();
		}
	}

	void startEndlessTimer()
	{
		if (timerAvailable)
		{
			endlessTimer.stop();
			endlessTimer.play();
		}
	}

	void stopEndlessTimer()
	{
		endlessTimer.stop();
	}
};
