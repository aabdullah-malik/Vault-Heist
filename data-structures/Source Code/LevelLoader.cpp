#include "LevelLoader.h"

#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

// Load level from JSON file
bool LevelLoader::loadLevel(const string& filePath, LevelData& level)
{
	ifstream file(filePath);

	if (!file.is_open())
	{
		cout << "Error: Could not open level file: " << filePath << endl;
		return false;
	}

	try
	{
		json data;
		file >> data;

		if (!data.is_object())
		{
			cout << "Error: Level data must be a JSON object." << endl;
			return false;
		}

		LevelData temp;

		// Required fields
		temp.id = data.at("id").get<string>();
		temp.title = data.at("title").get<string>();
		temp.act = data.at("act").get<int>();
		temp.structure = data.at("structure").get<string>();
		temp.challenge = data.at("challenge").get<string>();

		// Optional generation settings
		temp.seed = data.value("seed", 0);
		temp.difficulty = data.value("difficulty", 1);
		if (data.contains("generation"))
		{
			const json& generation = data.at("generation");
			temp.generated = generation.value("enabled", false);
			temp.nodeCount = generation.value("nodeCount", 15);
			temp.scenarioCount = generation.value("scenarioCount", 4);
			temp.minKey = generation.value("minKey", 10);
			temp.maxKey = generation.value("maxKey", 900);
		}

		// Traversal 
		temp.traversalType = data.value("traversalType", string(""));

		// Level settings
		temp.maxHints = data.value("maxHints", 2);

		// Additional campaign mission fields
		temp.allowAuto = data.value("allowAuto", false);
		temp.order = data.value("order", string(""));
		temp.extractions = data.value("extractions", 0);

		if (data.contains("requiredOperations"))
		{
			const json& items = data.at("requiredOperations");

			if (!items.is_array() || items.size() > 100)
			{
				return false;
			}

			temp.requiredOperationCount = (int)items.size();

			for (int i = 0; i < temp.requiredOperationCount; i++)
			{
				temp.requiredOperations[i] = items.at(i).get<string>();
			}
		}


		if (!validateLevel(temp))
		{
			cout << "Error: Invalid level configuration." << endl;
			return false;
		}

		level = temp;
		return true;
	}
	catch (const json::exception& error)
	{
		cout << "JSON error: " << error.what() << endl;
		return false;
	}
}

// Validate level configuration
bool LevelLoader::validateLevel(const LevelData& level)
{
	if (level.id.empty() || level.title.empty())
	{
		return false;
	}

	if (level.act < 1 || level.act > 4)
	{
		return false;
	}

	if (level.act == 1 && level.structure != "BINARY_TREE")
	{
		return false;
	}
	if (level.act == 2 && level.structure != "BST")
	{
		return false;
	}
	if (level.act == 3 && level.structure != "AVL")
	{
		return false;
	}
	if (level.act == 4 && level.structure != "MAX_HEAP")
	{
		return false;
	}

	if (level.challenge.empty() || level.difficulty < 1)
	{
		return false;
	}

	if (level.maxHints < 0)
	{
		return false;
	}

	return true;
}