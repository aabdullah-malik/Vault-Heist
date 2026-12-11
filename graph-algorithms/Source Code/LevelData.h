#pragma once
#include <string>
using namespace std;

struct LevelData
{
	string id, title;
	int act, level, source, destination;
	int maxHeat, mistakePenalty;
};