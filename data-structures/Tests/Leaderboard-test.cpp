#include "Leaderboard.h"
#include "NumberToString.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Counts results without global variables (same pattern as MaxHeap-test)
class TestResults
{
public:
	int passed;
	int failed;

	TestResults()
	{
		passed = 0;
		failed = 0;
	}

	void check(bool condition, const char* name)
	{
		if (condition)
		{
			cout << "[PASS] " << name << endl;
			passed++;
		}
		else
		{
			cout << "[FAIL] " << name << endl;
			failed++;
		}
	}
};

// True if the board's scores are exactly expected[0..n-1]
bool scoresAre(const Leaderboard& board, const int expected[], int n)
{
	if (board.size() != n)
	{
		return false;
	}
	for (int i = 0; i < n; i++)
	{
		if (board.get(i).score != expected[i])
		{
			return false;
		}
	}
	return true;
}

// Board with 10 entries: 1000, 900, ..., 100 (names P1..P10)
void fillTen(Leaderboard& board)
{
	for (int i = 0; i < 10; i++)
	{
		board.addScore("P" + intToString(i + 1), 1000 - 100 * i, 60 + i, 10 + i);
	}
}

void testEmpty(TestResults& t)
{
	cout << "\n=== EMPTY BOARD ===\n";
	Leaderboard board;
	t.check(board.size() == 0, "Empty: size is 0");
	t.check(board.rankFor(1) == 1 && board.rankFor(500) == 1, "Empty: any positive score would be rank 1");
}

void testZeroScore(TestResults& t)
{
	cout << "\n=== SCORE OF 0 ===\n";
	Leaderboard empty;
	t.check(empty.rankFor(0) == -1, "rankFor(0) = -1 even on an empty board");
	t.check(!empty.addScore("Zero", 0, 5, 1) && empty.size() == 0, "addScore rejects a score of 0");
	t.check(empty.rankFor(-10) == -1 && !empty.addScore("Neg", -10, 1, 1), "Negative scores are rejected too");

	Leaderboard partial;
	partial.addScore("A", 300, 1, 1);
	t.check(partial.rankFor(0) == -1 && !partial.addScore("Zero", 0, 1, 1) && partial.size() == 1,
		"Score of 0 rejected on a board with free places");
	t.check(partial.rankFor(1) == 2 && partial.addScore("One", 1, 1, 1) && partial.size() == 2,
		"A score of 1 is accepted");
}

void testSorted(TestResults& t)
{
	cout << "\n=== OUT-OF-ORDER ADDS ===\n";
	Leaderboard board;
	board.addScore("Ann", 300, 30, 3);
	board.addScore("Ben", 100, 10, 1);
	board.addScore("Cat", 500, 50, 5);
	board.addScore("Dan", 200, 20, 2);
	int expected[] = { 500, 300, 200, 100 };
	t.check(scoresAre(board, expected, 4), "Scores come back highest first");
	t.check(board.get(0).name == "Cat" && board.get(0).seconds == 50 && board.get(0).rounds == 5,
		"Name, seconds and rounds move with their score");
	t.check(board.get(3).name == "Ben", "Lowest score is last");
}

void testTies(TestResults& t)
{
	cout << "\n=== TIES ===\n";
	Leaderboard board;
	board.addScore("Old", 100, 1, 1);
	board.addScore("New", 100, 2, 2);
	t.check(board.get(0).name == "Old" && board.get(1).name == "New", "Equal scores: older entry stays above");
	t.check(board.rankFor(100) == 3, "rankFor an equal score goes below the existing ones");
	board.addScore("Top", 200, 3, 3);
	board.addScore("Newest", 100, 4, 4);
	t.check(board.get(0).name == "Top" && board.get(1).name == "Old" && board.get(2).name == "New" &&
		board.get(3).name == "Newest", "Three equal scores keep their insertion order");
}

void testFullBoard(TestResults& t)
{
	cout << "\n=== FULL BOARD ===\n";
	Leaderboard board;
	fillTen(board);
	t.check(board.size() == 10, "Ten entries fill the board");
	t.check(!board.addScore("Low", 50, 1, 1) && board.size() == 10 && board.get(9).score == 100,
		"11th score rejected when lower than the last");
	t.check(!board.addScore("Same", 100, 1, 1) && board.get(9).name == "P10",
		"11th score equal to the last is rejected (not higher)");
	t.check(board.addScore("Better", 150, 1, 1), "11th score accepted when higher than the last");
	int expected[] = { 1000, 900, 800, 700, 600, 500, 400, 300, 200, 150 };
	t.check(scoresAre(board, expected, 10) && board.get(9).name == "Better", "Last entry (100) pushed out");
	t.check(board.addScore("Champ", 2000, 1, 1) && board.get(0).name == "Champ" && board.get(9).score == 200,
		"A new top score pushes the rest down one place");
}

void testRankFor(TestResults& t)
{
	cout << "\n=== RANKFOR ===\n";
	Leaderboard board;
	fillTen(board);
	t.check(board.rankFor(5000) == 1, "rankFor above the top = 1");
	t.check(board.rankFor(950) == 2, "rankFor between 1000 and 900 = 2");
	t.check(board.rankFor(900) == 3, "rankFor equal to 900 = 3 (below the older 900)");
	t.check(board.rankFor(101) == 10, "rankFor just above the last = 10");
	t.check(board.rankFor(100) == -1 && board.rankFor(0) == -1, "rankFor too low on a full board = -1");

	Leaderboard partial;
	partial.addScore("A", 500, 1, 1);
	t.check(partial.rankFor(10) == 2, "rankFor on a board with space: below the last = next free rank");
}

void testNames(TestResults& t)
{
	cout << "\n=== NAME CLEANUP ===\n";
	t.check(Leaderboard::cleanName("  Nida  ") == "Nida", "Spaces trimmed at both ends");
	t.check(Leaderboard::cleanName("R2-D2!") == "R2D2", "Symbols removed, digits kept");
	t.check(Leaderboard::cleanName("Big Al") == "Big Al", "Inner space kept");
	t.check(Leaderboard::cleanName("") == "Thief", "Empty name becomes Thief");
	t.check(Leaderboard::cleanName("   ") == "Thief", "Only spaces becomes Thief");
	t.check(Leaderboard::cleanName("!!!|||") == "Thief", "Only symbols becomes Thief");
	t.check(Leaderboard::cleanName("ABCDEFGHIJKLMNOP") == "ABCDEFGHIJKL", "Cut to 12 characters");
	t.check(Leaderboard::cleanName("Hello World Again") == "Hello World", "Cut does not leave a trailing space");
	t.check(Leaderboard::cleanName("a|b") == "ab", "The file separator | is removed");

	Leaderboard board;
	board.addScore("  x|y!  ", 10, 1, 1);
	t.check(board.get(0).name == "xy", "addScore stores the cleaned name");
}

void testSaveLoad(TestResults& t, const string& folder)
{
	cout << "\n=== SAVE / LOAD ===\n";
	string path = folder + "\\leaderboard_test_roundtrip.txt";

	Leaderboard board;
	board.addScore("Nida", 6530, 51, 39);
	board.addScore("Big Al", 900, 80, 12);
	board.addScore("Thief", 900, 70, 11);
	t.check(board.save(path), "save() writes the file");

	Leaderboard loaded;
	t.check(loaded.load(path), "load() reads it back");
	bool same = loaded.size() == board.size();
	for (int i = 0; same && i < board.size(); i++)
	{
		same = loaded.get(i).name == board.get(i).name && loaded.get(i).score == board.get(i).score &&
			loaded.get(i).seconds == board.get(i).seconds && loaded.get(i).rounds == board.get(i).rounds;
	}
	t.check(same, "Round trip keeps every field and the order (tie order too)");

	// The file itself uses one name|score|seconds|rounds line per entry
	ifstream file(path);
	string first;
	getline(file, first);
	t.check(first == "Nida|6530|51|39", "File line format is name|score|seconds|rounds");
}

void testBrokenLines(TestResults& t, const string& folder)
{
	cout << "\n=== BROKEN LINES ===\n";
	string path = folder + "\\leaderboard_test_broken.txt";
	{
		ofstream file(path);
		file << "Good|500|10|5\n";
		file << "missing|1|2\n";           // too few fields
		file << "toomany|1|2|3|4\n";       // too many fields
		file << "letters|abc|2|3\n";       // score not a number
		file << "negative|-5|1|1\n";       // sign not allowed
		file << "huge|99999999999|1|1\n";  // too many digits
		file << "\n";                      // empty line
		file << "empty|||\n";              // empty numbers
		file << "|300|30|3\n";             // empty name -> Thief
		file << "Also Good|700|20|6\r\n";  // Windows line ending
	}

	Leaderboard board;
	board.load(path);
	int expected[] = { 700, 500, 300 };
	t.check(scoresAre(board, expected, 3), "Only the 3 valid lines are loaded, in order");
	t.check(board.size() == 3 && board.get(0).name == "Also Good" && board.get(2).name == "Thief",
		"CR removed and an empty name becomes Thief");
}

void testMissingFile(TestResults& t, const string& folder)
{
	cout << "\n=== MISSING FILE ===\n";
	Leaderboard board;
	board.addScore("Old", 100, 1, 1);
	bool ok = board.load(folder + "\\no_such_leaderboard_file_xyz.txt");
	t.check(!ok && board.size() == 0, "Missing file: load() returns false and the board is empty");

}

int main()
{
	TestResults t;
	string folder = ".";

	cout << "========== Leaderboard Tests ==========\n";
	cout << "Temp folder: " << folder << "\n";
	testEmpty(t);
	testZeroScore(t);
	testSorted(t);
	testTies(t);
	testFullBoard(t);
	testRankFor(t);
	testNames(t);
	testSaveLoad(t, folder);
	testBrokenLines(t, folder);
	testMissingFile(t, folder);
	cout << "\n========== Summary ==========\n";
	cout << "Passed: " << t.passed << "\nFailed: " << t.failed << "\n";
	return t.failed == 0 ? 0 : 1;
}
