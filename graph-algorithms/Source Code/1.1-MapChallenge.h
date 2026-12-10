#pragma once
#include "Graph.h"
#include <string>
using namespace std;

class MapChallenge
{
private:
	int question = 0, mistakes = 0;
public:
	void reset();
	int getQuestion() const;
	int getMistakes() const;
	bool finished() const;
	bool submit(const Graph& graph, int answer, const bool* vertices, const bool* edges);
	string prompt() const;
};
