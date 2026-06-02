#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

extern vector<string> words;
extern vector<string> clues;

extern char grid[15][15];

vector<string> guessed;
int score = 0;

// show clues
void showClues()
{
    cout << "\nClues:\n";
    for (int i = 0; i < words.size(); i++)
    {
        cout << words[i].length() << " letters: " << clues[i] << endl;
    }
}

// check guess
void guessWord()
{
    string guess;
    cout << "Enter word: ";
    cin >> guess;

    transform(guess.begin(), guess.end(), guess.begin(), ::toupper);

    for (int i = 0; i < words.size(); i++)
    {
        if (guess == words[i])
        {
            // check if already guessed
            for (auto &g : guessed)
            {
                if (g == guess)
                {
                    cout << "Already guessed!\n";
                    return;
                }
            }

            guessed.push_back(guess);
            score += guess.length() * 10;

            cout << "Correct! Score: " << score << endl;
            return;
        }
    }

    cout << "Wrong guess!\n";
}

// check win
bool checkWin()
{
    return guessed.size() == words.size();
}