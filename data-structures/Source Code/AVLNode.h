#pragma once
#include "BSTNode.h"

class AVLNode : public BSTNode
{
public:
	int height;
	int size;

	AVLNode(int id, int key) : BSTNode(id, key)
	{
		height = 1;
		size = 1;
	}

	int getHeight() override
	{
		return height;
	}

	void setHeight(int newHeight) override
	{
		height = newHeight;
	}

	int getSize() override
	{
		return size;
	}

	void setSize(int newSize) override
	{
		size = newSize;
	}
};