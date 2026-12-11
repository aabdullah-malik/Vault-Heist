#include "LevelManager.h"

// Load the requested mission
bool LevelManager::loadLevel(int act, int level)
{
	// Clear previous mission data
	graph.clear();
	currentLevel = LevelData();
	levelLoaded = false;

	// Validate act and level numbers
	if (act < 1 || act > 5 || (level != 1 && level != 2))
	{
		return false;
	}

	// Load the corresponding mission
	if (act == 1)
	{
		if (level == 1)
		{
			loadLevel1_1();
		}
		else
		{
			loadLevel1_2();
		}
	}
	else if (act == 2)
	{
		if (level == 1)
		{
			loadLevel2_1();
		}
		else
		{
			loadLevel2_2();
		}
	}
	else if (act == 3)
	{
		if (level == 1)
		{
			loadLevel3_1();
		}
		else
		{
			loadLevel3_2();
		}
	}
	else if (act == 4)
	{
		if (level == 1)
		{
			loadLevel4_1(0);
		}
		else
		{
			loadLevel4_2(0);
		}
	}
	else if (act == 5)
	{
		if (level == 1)
		{
			loadLevel5_1();
		}
		else
		{
			loadLevel5_2();
		}
	}

	// Mark the mission as loaded
	levelLoaded = true;

	return true;
}

// Reload the graph for a multi-round mission
void LevelManager::loadRound(int round)
{
	// Only Act 4 and Level 5.1 support multiple rounds
	if (!levelLoaded || (currentLevel.act != 4 && !(currentLevel.act == 5 && currentLevel.level == 1)))
	{
		return;
	}

	// Clear the previous round's graph
	graph.clear();

	if (currentLevel.act == 5)
	{
		// Both rounds use the same graph
		loadLevel5_1();
	}
	else if (currentLevel.level == 1)
	{
		loadLevel4_1(round);
	}
	else
	{
		loadLevel4_2(round);
	}
}

// Level 1.1 - Graph representations
void LevelManager::loadLevel1_1()
{
	currentLevel = { "1.1", "Map the City", 1, 1, -1, -1, 4, 1 };

	// Add vertices with fixed screen coordinates
	graph.addVertex("A", 465, 470);
	graph.addVertex("B", 650, 340);
	graph.addVertex("C", 650, 600);
	graph.addVertex("D", 890, 340);
	graph.addVertex("E", 890, 600);
	graph.addVertex("F", 1080, 470);

	// Create undirected edges
	graph.addEdge(0, 1);
	graph.addEdge(0, 2);
	graph.addEdge(1, 2);
	graph.addEdge(1, 3);
	graph.addEdge(2, 4);
	graph.addEdge(3, 4);
	graph.addEdge(4, 5);
}

// Level 1.2 - BFS, DFS, components and cycle detection
void LevelManager::loadLevel1_2()
{
	currentLevel = { "1.2", "Scout the Districts", 1, 2, 0, -1, 4, 1 };

	// Add vertices for two separate districts
	graph.addVertex("A", 480, 430);
	graph.addVertex("B", 650, 320);
	graph.addVertex("C", 650, 540);
	graph.addVertex("D", 830, 430);
	graph.addVertex("E", 1030, 330);
	graph.addVertex("F", 1030, 570);

	// Create a component containing a cycle
	graph.addEdge(0, 1);
	graph.addEdge(0, 2);
	graph.addEdge(1, 3);
	graph.addEdge(2, 3);

	// Create a separate connected component
	graph.addEdge(4, 5);
}

// Level 2.1 - Dijkstra
void LevelManager::loadLevel2_1()
{
	currentLevel = { "2.1", "Fastest Escape", 2, 1, 0, 5, 13, 1 };

	// Add source, destination and intermediate vertices
	graph.addVertex("A", 475, 470);
	graph.addVertex("B", 650, 325);
	graph.addVertex("C", 650, 600);
	graph.addVertex("D", 875, 325);
	graph.addVertex("E", 875, 600);
	graph.addVertex("F", 1080, 470);

	// Create directed edges with positive weights
	graph.addEdge(0, 1, 4, 0, true);
	graph.addEdge(0, 2, 2, 0, true);
	graph.addEdge(2, 1, 1, 0, true);
	graph.addEdge(1, 3, 2, 0, true);
	graph.addEdge(2, 4, 5, 0, true);
	graph.addEdge(3, 5, 2, 0, true);
	graph.addEdge(4, 5, 3, 0, true);
}

// Level 2.2 - Bellman-Ford
void LevelManager::loadLevel2_2()
{
	currentLevel = { "2.2", "Toll Trap", 2, 2, 0, 5, 4, 1 };

	// Add source, destination and intermediate vertices
	graph.addVertex("A", 475, 470);
	graph.addVertex("B", 650, 325);
	graph.addVertex("C", 650, 600);
	graph.addVertex("D", 875, 325);
	graph.addVertex("E", 875, 600);
	graph.addVertex("F", 1080, 470);

	// Create directed weighted edges
	graph.addEdge(0, 1, 4, 0, true);
	graph.addEdge(0, 2, 2, 0, true);
	graph.addEdge(2, 1, 1, 0, true);
	graph.addEdge(1, 3, 2, 0, true);
	graph.addEdge(2, 4, 5, 0, true);
	graph.addEdge(3, 5, 2, 0, true);
	graph.addEdge(4, 5, 3, 0, true);

	// Introduce a negative cycle
	graph.addEdge(3, 2, -5, 0, true);
}

// Level 3.1 - Kruskal
void LevelManager::loadLevel3_1()
{
	currentLevel = { "3.1", "Build the Tunnel", 3, 1, 0, -1, 4, 1 };

	// Add vertices
	graph.addVertex("A", 475, 470);
	graph.addVertex("B", 650, 325);
	graph.addVertex("C", 650, 600);
	graph.addVertex("D", 875, 325);
	graph.addVertex("E", 875, 600);
	graph.addVertex("F", 1080, 470);

	// Create weighted undirected edges
	graph.addEdge(0, 1, 1);
	graph.addEdge(0, 2, 2);
	graph.addEdge(1, 2, 2);
	graph.addEdge(1, 3, 4);
	graph.addEdge(2, 4, 3);
	graph.addEdge(3, 4, 5);
	graph.addEdge(3, 5, 3);
	graph.addEdge(4, 5, 6);
}

// Level 3.2 - Prim
void LevelManager::loadLevel3_2()
{
	currentLevel = { "3.2", "Power the District", 3, 2, 0, -1, 4, 1 };

	// Add vertices with A as the starting vertex
	graph.addVertex("A", 475, 470);
	graph.addVertex("B", 650, 325);
	graph.addVertex("C", 650, 600);
	graph.addVertex("D", 875, 325);
	graph.addVertex("E", 875, 600);
	graph.addVertex("F", 1080, 470);

	// Create weighted undirected edges
	graph.addEdge(0, 1, 1);
	graph.addEdge(0, 2, 2);
	graph.addEdge(1, 2, 2);
	graph.addEdge(1, 3, 4);
	graph.addEdge(2, 4, 3);
	graph.addEdge(3, 4, 5);
	graph.addEdge(3, 5, 3);
	graph.addEdge(4, 5, 6);
}

// Level 4.1 - Topological sorting
void LevelManager::loadLevel4_1(int round)
{
	currentLevel = { "4.1", "Schedule the Heist", 4, 1, -1, -1, 4, 1 };

	// Add task vertices
	graph.addVertex("A", 465, 470);
	graph.addVertex("B", 650, 340);
	graph.addVertex("C", 650, 600);
	graph.addVertex("D", 890, 340);
	graph.addVertex("E", 890, 600);
	graph.addVertex("F", 1080, 470);

	// Create directed task dependencies
	graph.addEdge(0, 1, 1, 0, true);
	graph.addEdge(0, 2, 1, 0, true);
	graph.addEdge(1, 3, 1, 0, true);
	graph.addEdge(2, 3, 1, 0, true);
	graph.addEdge(2, 4, 1, 0, true);
	graph.addEdge(3, 5, 1, 0, true);
	graph.addEdge(4, 5, 1, 0, true);

	// Create a directed cycle in the second round
	if (round == 1)
	{
		graph.addEdge(5, 2, 1, 0, true);
	}
}

// Level 4.2 - Bipartite graph
void LevelManager::loadLevel4_2(int round)
{
	currentLevel = { "4.2", "Crew Assignment", 4, 2, -1, -1, 4, 1 };

	// Add crew vertices
	graph.addVertex("A", 465, 470);
	graph.addVertex("B", 650, 340);
	graph.addVertex("C", 650, 600);
	graph.addVertex("D", 890, 340);
	graph.addVertex("E", 890, 600);
	graph.addVertex("F", 1080, 470);

	// Create an undirected bipartite graph
	graph.addEdge(0, 1);
	graph.addEdge(0, 2);
	graph.addEdge(1, 3);
	graph.addEdge(2, 4);
	graph.addEdge(3, 5);
	graph.addEdge(4, 5);
	graph.addEdge(1, 4);

	// Introduce an odd cycle in the second round
	if (round == 1)
	{
		graph.addEdge(3, 4);
	}
}

// Level 5.1 - Bridges and articulation points
void LevelManager::loadLevel5_1()
{
	currentLevel = { "5.1", "Find the Weak Point", 5, 1, -1, -1, 4, 1 };

	// Add district vertices
	graph.addVertex("A", 460, 350);
	graph.addVertex("B", 460, 590);
	graph.addVertex("C", 610, 470);
	graph.addVertex("D", 790, 470);
	graph.addVertex("E", 930, 350);
	graph.addVertex("F", 930, 590);
	graph.addVertex("G", 1080, 470);

	// Create the first cycle
	graph.addEdge(0, 1);
	graph.addEdge(1, 2);
	graph.addEdge(0, 2);

	// Connect both cycles through a bridge
	graph.addEdge(2, 3);

	// Create the second cycle
	graph.addEdge(3, 4);
	graph.addEdge(4, 5);
	graph.addEdge(3, 5);

	// Connect the final vertex through another bridge
	graph.addEdge(5, 6);
}

// Level 5.2 - Edmonds-Karp maximum flow
void LevelManager::loadLevel5_2()
{
	currentLevel = { "5.2", "Escape Capacity", 5, 2, 0, 7, 4, 1 };

	// Add source, sink and intermediate vertices
	graph.addVertex("S", 445, 470);
	graph.addVertex("A", 640, 470);
	graph.addVertex("B", 880, 470);
	graph.addVertex("C", 750, 610);
	graph.addVertex("D", 960, 610);
	graph.addVertex("E", 540, 335);
	graph.addVertex("F", 760, 335);
	graph.addVertex("T", 1090, 470);

	// Create directed edges with flow capacities
	// addEdge(from, to, weight, capacity, directed)
	graph.addEdge(0, 1, 1, 2, true);
	graph.addEdge(1, 2, 1, 2, true);
	graph.addEdge(2, 7, 1, 2, true);
	graph.addEdge(1, 3, 1, 1, true);
	graph.addEdge(3, 4, 1, 1, true);
	graph.addEdge(4, 7, 1, 1, true);
	graph.addEdge(0, 5, 1, 1, true);
	graph.addEdge(5, 6, 1, 1, true);
	graph.addEdge(6, 2, 1, 1, true);
}

// Return current mission information
const LevelData& LevelManager::getLevel() const
{
	return currentLevel;
}

// Return the current mission graph
const Graph& LevelManager::getGraph() const
{
	return graph;
}

// Check whether a mission is loaded
bool LevelManager::isLevelLoaded() const
{
	return levelLoaded;
}