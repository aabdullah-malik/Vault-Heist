#pragma once
#include "TreeNode.h"

class BSTNode : public TreeNode
{
public:
	int key;
	int treasure;

	BSTNode(int id, int key, int treasure = 0) : TreeNode(id, key)
	{
		this->key = key;
		this->treasure = treasure;
	}

	int getKey() override
	{
		return key;
	}

	void setKey(int newKey) override
	{
		key = newKey;
		value = newKey;
	}

	int getTreasure() override
	{
		return treasure;
	}

	void setTreasure(int newTreasure) override
	{
		treasure = newTreasure;
	}

	virtual int getHeight()
	{
		return 1;
	}

	virtual void setHeight(int newHeight)
	{
	}

	virtual int getSize()
	{
		return 1;
	}

	virtual void setSize(int newSize)
	{
	}
};
