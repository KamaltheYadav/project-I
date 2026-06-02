#include "common.cpp"
#include <iostream>
#include <vector>
#include <set>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

void addRandomHints(char revealGrid[GS][GS], char solutionGrid[GS][GS], int hintCount = 20) {
    std::srand(std::time(nullptr));

    int added = 0;
    while (added < hintCount) {
        int r = rand() % GS;
        int c = rand() % GS;

        if (solutionGrid[r][c] != '.' && revealGrid[r][c] == ' ') {
            revealGrid[r][c] = solutionGrid[r][c];
            added++;
        }
    }
}

void buildRevealGrid(char grid[GS][GS], char reveal[GS][GS]) {
    for (int r = 0; r < GS; r++)
        for (int c = 0; c < GS; c++)
            reveal[r][c] = (grid[r][c] == '.') ? '.' : ' ';
}

void revealWord(char reveal[GS][GS], const PlacedWord& p) {
    for (int i = 0; i < (int)p.word.size(); i++) {
        int r = p.row + (p.direction == VERTICAL ? i : 0);
        int c = p.col + (p.direction == HORIZONTAL ? i : 0);
        reveal[r][c] = p.word[i];
    }
}

void printGrid(char grid[GS][GS], char reveal[GS][GS]) {
    for (int r = 0; r < GS; r++) {
        for (int c = 0; c < GS; c++) {
            if (reveal[r][c] == '.') std::cout << ". ";
            else if (reveal[r][c] == ' ') std::cout << "_ ";
            else std::cout << reveal[r][c] << " ";
        }
        std::cout << "\n";
    }
}

int guessWord(char reveal[GS][GS],
              const std::vector<PlacedWord>& placed,
              std::set<std::string>& guessed,
              const std::string& g) {

    std::string u = g;
    for (char& c : u) c = toupper(c);

    if (guessed.count(u)) return 0;

    for (auto& p : placed) {
        if (p.word == u) {
            guessed.insert(u);
            revealWord(reveal, p);
            return 10 * u.size();
        }
    }

    return 0;
}

void addHints(char reveal[GS][GS],
              const std::vector<PlacedWord>& placed) {

    for (auto& p : placed)
        reveal[p.row][p.col] = p.word[0];
}