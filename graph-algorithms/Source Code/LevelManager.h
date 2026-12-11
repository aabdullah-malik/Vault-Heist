#pragma once
#include "LevelData.h"
#include "Graph.h"

class LevelManager
{
private:
	// Store the current mission and its graph
	LevelData currentLevel;
	Graph graph;
	bool levelLoaded = false;

	// Load individual mission graphs
	void loadLevel1_1();
	void loadLevel1_2();
	void loadLevel2_1();
	void loadLevel2_2();
	void loadLevel3_1();
	void loadLevel3_2();
	void loadLevel4_1(int round);
	void loadLevel4_2(int round);
	void loadLevel5_1();
	void loadLevel5_2();

public:
	// Load the requested mission
	bool loadLevel(int act, int level);

	// Reload the graph for another round
	void loadRound(int round);

	// Access current mission information
	const LevelData& getLevel() const;
	const Graph& getGraph() const;
	bool isLevelLoaded() const;
};