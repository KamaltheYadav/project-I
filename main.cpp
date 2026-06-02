#include <iostream>
#include <vector>

using namespace std;

// from dictionary.cpp
void loadDictionary();
extern vector<string> words;

// from generator.cpp
void initGrid();
void printGrid();
void generatePuzzle(vector<string>& words);

// from game.cpp
void guessWord();
void showClues();
bool checkWin();

int main()
{
    loadDictionary();

    initGrid();
    generatePuzzle(words);

    int choice;

    while (true)
    {
        cout << "\n===== CROSSWORD GAME =====\n";
        cout << "1. Show Grid\n";
        cout << "2. Show Clues\n";
        cout << "3. Guess Word\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            printGrid();
        }
        else if (choice == 2)
        {
            showClues();
        }
        else if (choice == 3)
        {
            guessWord();

            if (checkWin())
            {
                cout << "\n🎉 You completed the puzzle!\n";
                break;
            }
        }
        else
        {
            break;
        }
    }

    return 0;
}