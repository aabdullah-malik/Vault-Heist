#pragma once
#include <string>

// One row of the leaderboard
class LeaderboardEntry
{
public:
	std::string name;
	int score;
	int seconds;   // time survived
	int rounds;

	LeaderboardEntry()
	{
		name = "";
		score = 0;
		seconds = 0;
		rounds = 0;
	}
};

// Endless Mode top 10, highest score first, kept in our own fixed array (no SFML, no STL).
// File format: one line per entry, "name|score|seconds|rounds".
class Leaderboard
{
public:
	static const int MAX_ENTRIES = 10;
	static const int MAX_NAME_LENGTH = 12;

private:
	LeaderboardEntry entries[MAX_ENTRIES];
	int count;

	static bool parseNumber(const std::string& text, int& value);

public:
	Leaderboard();

	int size() const;
	const LeaderboardEntry& get(int index) const;   // index must be 0 .. size()-1
	void clear();

	// Adds the score in rank order; false if the board is full and the score is too low
	bool addScore(const std::string& name, int score, int seconds, int rounds);

	// Rank (1 = top) the score would get, or -1 if it would not make the board (a score of 0 never does)
	int rankFor(int score) const;

	// Letters, digits and spaces only, trimmed, at most 12 characters; empty becomes "Thief"
	static std::string cleanName(const std::string& raw);

	// A missing file gives an empty board (returns false); broken lines are skipped
	bool load(const std::string& path);
	// False if the file cannot be written (e.g. its folder does not exist)
	bool save(const std::string& path) const;
};
