#pragma once
#include "GameEvent.h"

// Growable list of events 
class EventLog
{
private:
	GameEvent* events;
	int count;
	int capacity;

	void grow();

public:
	EventLog();
	~EventLog();

	void add(int type, int a = 0, int b = 0, int c = 0, int d = 0, int e = 0);
	const GameEvent& get(int index) const; // index must be 0 to size()-1
	int size() const;
	void clear();
};
