#include "Leaderboard.h"
#include <fstream>

using namespace std;

Leaderboard::Leaderboard()
{
	count = 0;
}

int Leaderboard::size() const
{
	return count;
}

const LeaderboardEntry& Leaderboard::get(int index) const
{
	return entries[index];
}

void Leaderboard::clear()
{
	count = 0;
}

// The new score goes above the first entry with a strictly lower score,
// so on equal scores the older entry stays above
int Leaderboard::rankFor(int score) const
{
	// A score of 0 (or less) never makes the board
	if (score <= 0)
	{
		return -1;
	}

	for (int i = 0; i < count; i++)
	{
		if (score > entries[i].score)
		{
			return i + 1;
		}
	}

	if (count < MAX_ENTRIES)
	{
		return count + 1;
	}
	return -1;
}

// Insertion style: entries below the new position shift down one place (the last one falls off when full)
bool Leaderboard::addScore(const string& name, int score, int seconds, int rounds)
{
	int rank = rankFor(score);

	if (rank == -1)
	{
		return false;
	}

	int position = rank - 1;

	if (count < MAX_ENTRIES)
	{
		count++;
	}

	for (int i = count - 1; i > position; i--)
	{
		entries[i] = entries[i - 1];
	}

	entries[position].name = cleanName(name);
	entries[position].score = score;
	entries[position].seconds = seconds;
	entries[position].rounds = rounds;
	return true;
}

// Keeps letters, digits and spaces, trims spaces at both ends, cuts to 12 characters
string Leaderboard::cleanName(const string& raw)
{
	string kept = "";

	for (int i = 0; i < (int)raw.length(); i++)
	{
		char c = raw[i];
		bool letter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
		bool digit = c >= '0' && c <= '9';

		if (letter || digit || c == ' ')
		{
			kept += c;
		}
	}

	int start = 0;
	int end = (int)kept.length() - 1;

	while (start <= end && kept[start] == ' ')
	{
		start++;
	}
	while (end >= start && kept[end] == ' ')
	{
		end--;
	}

	if (start > end)
	{
		return "Thief";
	}

	string trimmed = kept.substr(start, end - start + 1);

	if ((int)trimmed.length() > MAX_NAME_LENGTH)
	{
		trimmed = trimmed.substr(0, MAX_NAME_LENGTH);

		// Cutting may leave a space at the end
		while (!trimmed.empty() && trimmed[trimmed.length() - 1] == ' ')
		{
			trimmed.erase(trimmed.length() - 1);
		}
	}

	return trimmed;
}

// Digits only (no sign), at most 9 of them so the int cannot overflow
bool Leaderboard::parseNumber(const string& text, int& value)
{
	if (text.empty() || (int)text.length() > 9)
	{
		return false;
	}

	int result = 0;

	for (int i = 0; i < (int)text.length(); i++)
	{
		if (text[i] < '0' || text[i] > '9')
		{
			return false;
		}
		result = result * 10 + (text[i] - '0');
	}

	value = result;
	return true;
}

// Reads "name|score|seconds|rounds" lines; anything else is skipped
bool Leaderboard::load(const string& path)
{
	clear();

	ifstream file(path);

	if (!file.is_open())
	{
		return false;
	}

	string line;

	while (getline(file, line))
	{
		// Windows line endings leave a '\r' at the end
		if (!line.empty() && line[line.length() - 1] == '\r')
		{
			line.erase(line.length() - 1);
		}

		// Split into exactly four fields at the '|' characters
		string fields[4];
		int fieldCount = 0;
		bool tooMany = false;

		for (int i = 0; i < (int)line.length(); i++)
		{
			if (line[i] == '|')
			{
				fieldCount++;

				if (fieldCount > 3)
				{
					tooMany = true;
					break;
				}
			}
			else
			{
				fields[fieldCount] += line[i];
			}
		}

		if (tooMany || fieldCount != 3)
		{
			continue;
		}

		int score = 0;
		int seconds = 0;
		int rounds = 0;

		if (!parseNumber(fields[1], score) || !parseNumber(fields[2], seconds) || !parseNumber(fields[3], rounds))
		{
			continue;
		}

		addScore(fields[0], score, seconds, rounds);
	}

	return true;
}

// Writes the board; returns false if the file cannot be opened (e.g. the folder is missing).
// The data/ folder is kept in git with an empty .gitkeep file, so it always exists.
bool Leaderboard::save(const string& path) const
{
	ofstream file(path);

	if (!file.is_open())
	{
		return false;
	}

	for (int i = 0; i < count; i++)
	{
		file << entries[i].name << "|" << entries[i].score << "|" << entries[i].seconds << "|"
			<< entries[i].rounds << "\n";
	}

	return true;
}
