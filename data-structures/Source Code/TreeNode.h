#pragma once
#include <iostream>

class TreeNode
{
public:
	int id;
	int value;

	TreeNode* left;
	TreeNode* right;

	TreeNode(int id, int value)
	{
		this->id = id;
		this->value = value;

		left = NULL;
		right = NULL;
	}

	virtual ~TreeNode()
	{
	}

	virtual int getKey()
	{
		return value;
	}

	virtual void setKey(int key)
	{
		value = key;
	}

	virtual int getTreasure()
	{
		return 0;
	}

	virtual void setTreasure(int treasure)
	{
	}

	virtual int getHeight()
	{
		return 0;
	}

	virtual void setHeight(int newHeight)
	{
	}

	virtual int getSize()
	{
		return 0;
	}

	virtual void setSize(int newSize)
	{
	}
};
