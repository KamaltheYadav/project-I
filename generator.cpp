#include <iostream>
#include <vector>
using namespace std;

const int SIZE = 15;

char grid[SIZE][SIZE];

// init grid
void initGrid()
{
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            grid[i][j] = '.';
}

// print grid
void printGrid()
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            cout << grid[i][j] << " ";
        }
        cout << endl;
    }
}

// place first word center
void placeFirstWord(string word)
{
    int row = SIZE / 2;
    int col = (SIZE - word.length()) / 2;

    for (int i = 0; i < word.length(); i++)
    {
        grid[row][col + i] = word[i];
    }
}

// check placement horizontal
bool canPlace(string word, int row, int col)
{
    if (col + word.length() >= SIZE) return false;

    for (int i = 0; i < word.length(); i++)
    {
        if (grid[row][col + i] != '.' &&
            grid[row][col + i] != word[i])
            return false;
    }

    return true;
}

// place word
void placeWord(string word, int row, int col)
{
    for (int i = 0; i < word.length(); i++)
        grid[row][col + i] = word[i];
}

// try place word
void tryPlaceWord(string word)
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (canPlace(word, i, j))
            {
                placeWord(word, i, j);
                return;
            }
        }
    }
}

// generate puzzle
void generatePuzzle(vector<string>& words)
{
    if (words.empty()) return;

    placeFirstWord(words[0]);

    for (int i = 1; i < words.size(); i++)
    {
        tryPlaceWord(words[i]);
    }
}