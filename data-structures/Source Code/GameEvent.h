#pragma once

#include "NumberToString.h"
#include <string>
using namespace std;

// Stores information about one operation performed on a data structure
class GameEvent
{
public:
	// Tree operations
	static const int ROTATE = 6;
	static const int BALANCE_ALERT = 9;

	// Heap operations
	static const int HEAP_BUILD = 11;
	static const int HEAP_SWAP = 12;
	static const int HEAPIFY_START = 13;
	static const int HEAPIFY_DONE = 14;
	static const int EXTRACT_MAX = 15;
	static const int MARK_SORTED = 16;
	static const int HEAP_SIZE_CHANGE = 17;
	static const int HEAP_SORT_COMPLETE = 18;
	static const int HEAP_COMPARE = 19;
	static const int HEAP_INSERT = 20;
	static const int INVALID_ACTION = 21;
	static const int DONE = 22;

	// type identifies the operation
	// a, b, c, d, e store details depending on the operation
	int type;
	int a;
	int b;
	int c;
	int d;
	int e;

	// Initialize an empty event
	GameEvent()
	{
		type = 0;
		a = 0;
		b = 0;
		c = 0;
		d = 0;
		e = 0;
	}

	// Create an event with the given information
	GameEvent(int type, int a, int b, int c, int d, int e)
	{
		this->type = type;
		this->a = a;
		this->b = b;
		this->c = c;
		this->d = d;
		this->e = e;
	}

	// Convert an event into readable text for the game
	string describe() const
	{
		if (type == ROTATE)
		{
			// a = rotation type, b = node where rotation occurred
			string names[5] = { "?", "LL", "RR", "LR", "RL" };
			string name = "?";

			if (a >= 1 && a <= 4)
			{
				name = names[a];
			}

			return "ROTATE " + name + " at " + intToString(b);
		}

		if (type == BALANCE_ALERT)
		{
			// a = node value, b = balance factor
			return "BALANCE_ALERT at " + intToString(a) + " (balance " + intToString(b) + ")";
		}

		if (type == HEAP_BUILD)
		{
			return "HEAP_BUILD on " + intToString(a) + " elements";
		}

		if (type == HEAP_SWAP)
		{
			// a and b are the indices being swapped
			return "HEAP_SWAP index " + intToString(a) + " <-> " + intToString(b);
		}

		if (type == HEAPIFY_START)
		{
			return "HEAPIFY_START at index " + intToString(a) + " (heap size " + intToString(b) + ")";
		}

		if (type == HEAPIFY_DONE)
		{
			return "HEAPIFY_DONE at index " + intToString(a);
		}

		if (type == EXTRACT_MAX)
		{
			// a = maximum value removed from the heap
			return "EXTRACT_MAX value " + intToString(a);
		}

		if (type == MARK_SORTED)
		{
			return "MARK_SORTED index " + intToString(a) + " = " + intToString(b);
		}

		if (type == HEAP_SIZE_CHANGE)
		{
			return "HEAP_SIZE_CHANGE " + intToString(a) + " -> " + intToString(b);
		}

		if (type == HEAP_SORT_COMPLETE)
		{
			return "HEAP_SORT_COMPLETE (" + intToString(a) + " elements)";
		}

		if (type == HEAP_COMPARE)
		{
			return "COMPARE index " + intToString(a) + " with " + intToString(b);
		}

		if (type == HEAP_INSERT)
		{
			return "HEAP_INSERT value " + intToString(b) + " at index " + intToString(a);
		}

		if (type == INVALID_ACTION)
		{
			return "INVALID move on index " + intToString(a) + " and " + intToString(b);
		}

		if (type == DONE)
		{
			return "DONE";
		}

		// Default message for events without a specific description
		return "EVENT " + intToString(type);
	}
};
