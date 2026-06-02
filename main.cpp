#include "common.cpp"
#include <iostream>
#include <vector>
#include <set>
#include <ctime>
#include <cstdlib>

std::vector<WordEntry> loadWords(const std::string&);

std::vector<PlacedWord> generatePuzzle(char[GS][GS], const std::vector<std::string>&);

void initGrid(char[GS][GS]);
void buildRevealGrid(char[GS][GS], char[GS][GS]);
void addHints(char[GS][GS], const std::vector<PlacedWord>&);
void printGrid(char[GS][GS], char[GS][GS]);
int guessWord(char[GS][GS], const std::vector<PlacedWord>&,
              std::set<std::string>&, const std::string&);

std::vector<std::string> pickWords(const std::vector<WordEntry>& dict) {
    std::vector<std::string> w;
    for (auto& d : dict)
        if (d.word.size() >= 4 && d.word.size() <= 11)
            w.push_back(d.word);
    return w;
}

int main() {

    char grid[GS][GS];
    char reveal[GS][GS];

    auto dict = loadWords("data/words.txt");
    auto words = pickWords(dict);

    initGrid(grid);

    auto placed = generatePuzzle(grid, words);

    buildRevealGrid(grid, reveal);
    addHints(reveal, placed);

    std::set<std::string> guessed;
    int score = 0;

    while (true) {

        printGrid(grid, reveal);

        std::string g;
        std::cin >> g;

        score += guessWord(reveal, placed, guessed, g);

        std::cout << "Score: " << score << "\n";
    }
}