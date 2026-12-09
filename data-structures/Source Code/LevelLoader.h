#pragma once

#include "LevelData.h"
#include <string>

using namespace std;

class LevelLoader
{
private:
	bool validateLevel(const LevelData& level);

public:
	// Load a level from a JSON file
	bool loadLevel(const string& filePath, LevelData& level);
};