#pragma once

class UnionFind
{
private:
	static const int MAX_SIZE = 50;

	int parent[MAX_SIZE];
	int rank[MAX_SIZE];
	int size;
	int componentCount;

public:
	UnionFind();

	void initialize(int n);

	int find(int vertexId); // Return the parent using path compression
	bool unite(int u, int v);
	bool isConnected(int u, int v);

	int getComponentCount() const;
	bool isValidVertex(int vertexId) const;
};