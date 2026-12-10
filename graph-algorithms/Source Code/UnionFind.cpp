#include "UnionFind.h"

UnionFind::UnionFind()
{
	size = 0;
	componentCount = 0;
}

void UnionFind::initialize(int n)
{
	if (n < 0 || n > MAX_SIZE)
	{
		size = 0;
		componentCount = 0;
		return;
	}

	componentCount = n;
	size = n;

	for (int i = 0; i < n; i++)
	{
		rank[i] = 0;
		parent[i] = i;
	}
}

int UnionFind::find(int vertexId)
{
	if (!isValidVertex(vertexId))
	{
		return -1;
	}

	if (parent[vertexId] == vertexId)
	{
		return vertexId;
	}

	return parent[vertexId] = find(parent[vertexId]);
}

bool UnionFind::unite(int u, int v)
{
	if (!isValidVertex(u) || !isValidVertex(v))
	{
		return false;
	}

	int parA = find(u);
	int parB = find(v);

	if (parA == parB)
	{
		return false;
	}

	if (rank[parA] == rank[parB])
	{
		parent[parB] = parA;
		rank[parA]++;
	}
	else if (rank[parA] > rank[parB])
	{
		parent[parB] = parA;
	}
	else if (rank[parB] > rank[parA])
	{
		parent[parA] = parB;
	}

	componentCount--;

	return true;
}

bool UnionFind::isConnected(int u, int v)
{
	if (!isValidVertex(u) || !isValidVertex(v))
	{
		return false;
	}

	if (find(u) == find(v))
	{
		return true;
	}

	return false;
}

int UnionFind::getComponentCount() const
{
	return componentCount;
}

bool UnionFind::isValidVertex(int vertexId) const
{
	if (vertexId >= 0 && vertexId < size)
	{
		return true;
	}

	return false;
}