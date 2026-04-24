/*
 * Homework 6: Scrabble Game Scoring Program
 *
 * This program reads a Scrabble game file, scores each player's words,
 * reports rejected words, prints each player's best word and total score,
 * and then announces the winning player.
 */
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

// This function looks up the points for one letter and returns it.
int letterScore(char c);

// This function computes the score for a complete word. If the word
// is too short (one character) or it contains non-letters, a message
// is printed and the score for that word is set to zero.
int wordScore(string word);

// This function reads all the words for one player from the file
// attached to fin, prints the highest scoring word and its score and
// returns the total score for the player.
int scoreOnePlayer(ifstream& fin);

int main()
{
  string filename;
  int numPlayers;
  int winningPlayer = 0;
  int winningScore = 0;

  cin >> filename;

  ifstream fin(filename.c_str());
  if (fin.fail()) {
    cout << "Could not open file: " << filename << endl;
    return 1;
  }

  fin >> numPlayers;

  for (int player = 1; player <= numPlayers; player++) {
    cout << "==== PLAYER " << player << " ====" << endl;

    int playerScore = scoreOnePlayer(fin);
    cout << "Total score = " << playerScore << endl;

    if (player == 1 || playerScore > winningScore) {
      winningPlayer = player;
      winningScore = playerScore;
    }
  }

  cout << endl;
  cout << "PLAYER " << winningPlayer << " has the winning score of "
       << winningScore << endl;

  fin.close();

  return 0;
}

/*
 * Return the Scrabble point value for one letter.
 * Uppercase and lowercase letters are handled the same way.
 */
int letterScore(char c)
{
  // Letters are stored in strings for each point value. They are
  // stored as uppercase but the code should be written to also match
  // lowercase letters. The find() function for strings
  // can be used to find which score matches. If a character is not in
  // the list, it gets a zero score.
  const int SETSIZE = 7;
  string letterSets[SETSIZE] = {"AEIOULNRST", "DG", "BCMP", "FHVWY",
                                "K", "JX", "QZ"};
  int values[SETSIZE] = {1, 2, 3, 4, 5, 8, 10};
  char upperChar = static_cast<char>(toupper(static_cast<unsigned char>(c)));

  for (int i = 0; i < SETSIZE; i++) {
    if (letterSets[i].find(upperChar) != string::npos) {
      return values[i];
    }
  }

  return 0;
}

/*
 * Return the Scrabble score for a word.
 * Invalid words are reported and receive a score of zero.
 */
int wordScore(string word)
{
  int score = 0;

  if (word.length() < 2) {
    cout << "REJECTED: " << word << endl;
    return 0;
  }

  for (size_t i = 0; i < word.length(); i++) {
    int currentLetterScore = letterScore(word[i]);

    if (currentLetterScore == 0) {
      cout << "REJECTED: " << word << endl;
      return 0;
    }

    score += currentLetterScore;
  }

  return score;
}

/*
 * Score one player's words, print that player's best word,
 * and return the player's total score.
 */
int scoreOnePlayer(ifstream& fin)
{
  string word;
  string bestWord;
  int bestWordScore = 0;
  int totalScore = 0;

  while (fin >> word && word != "ZZZZ") {
    int currentWordScore = wordScore(word);
    totalScore += currentWordScore;

    if (currentWordScore > bestWordScore) {
      bestWord = word;
      bestWordScore = currentWordScore;
    }
  }

  cout << "Best word = " << bestWord << " with score " << bestWordScore
       << endl;

  return totalScore;
}
