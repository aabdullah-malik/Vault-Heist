#include "1.1-MapChallenge.h"

void MapChallenge::reset()
{
	question = 0;
	mistakes = 0;
}
int MapChallenge::getQuestion() const
{
	return question;
}
int MapChallenge::getMistakes() const
{
	return mistakes;
}
bool MapChallenge::finished() const
{
	return question == 7;
}
string MapChallenge::prompt() const
{
	const string prompts[7] = {"How many vertices?", "How many edges?", "What is the degree of B?", "Select all neighbours of E.", "Select the adjacency list of C.", "Matrix entry A,D: 0 or 1?", "Select all edges incident to D."};
	if (finished())
	{
		return "Mission complete";
	}
	return prompts[question];
}
bool MapChallenge::submit(const Graph& graph, int answer, const bool* vertices, const bool* edges)
{
	if (finished())
	{
		return false;
	}
	bool correct = true;
	if (question == 0)
	{
		correct = answer == graph.getVertexCount();
	}
	else if (question == 1)
	{
		correct = answer == graph.getEdgeCount();
	}
	else if (question == 2)
	{
		correct = answer == graph.getDegree(1);
	}
	else if (question == 3 || question == 4)
	{
		int vertex = question == 3 ? 4 : 2;  // Selecting the required vertex (C or E)
		for (int i = 0; i < graph.getVertexCount(); i++)
		{
			if (vertices[i] != graph.hasEdge(vertex, i))  // Checking the player's selection
			{
				correct = false;
			}
		}
	}
	else if (question == 5)
	{
		correct = answer == (graph.hasEdge(0, 3) ? 1 : 0);
	}
	else
	{
		for (int i = 0; i < graph.getEdgeCount(); i++)
		{
			const Edge* edge = graph.getEdge(i);
			if (edges[i] != (edge->from == 3 || edge->to == 3))  // Checks whether D is either endpoint of the edge
			{
				correct = false;
			}
		}
	}
	if (correct)
	{
		question++;
	}
	else
	{
		mistakes++;
	}
	return correct;
}
