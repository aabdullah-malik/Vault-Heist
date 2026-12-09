#include "EventLog.h"

EventLog::EventLog()
{
	capacity = 64;
	count = 0;
	events = new GameEvent[capacity];
}

EventLog::~EventLog()
{
	delete[] events;
}

// Doubles the array when it is full: O(n) copy, but rare, so add() is O(1) on average
void EventLog::grow()
{
	int newCapacity = capacity * 2;
	GameEvent* bigger = new GameEvent[newCapacity];

	for (int i = 0; i < count; i++)
	{
		bigger[i] = events[i];
	}

	delete[] events;
	events = bigger;
	capacity = newCapacity;
}

void EventLog::add(int type, int a, int b, int c, int d, int e)
{
	if (count == capacity)
	{
		grow();
	}

	events[count] = GameEvent(type, a, b, c, d, e);
	count++;
}

const GameEvent& EventLog::get(int index) const
{
	return events[index];
}

int EventLog::size() const
{
	return count;
}

void EventLog::clear()
{
	count = 0;
}
