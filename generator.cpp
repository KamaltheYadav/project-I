#include "common.cpp"
#include <iostream>
#include <vector>

void initGrid(char grid[GS][GS]) {
    for (int r = 0; r < GS; r++)
        for (int c = 0; c < GS; c++)
            grid[r][c] = '.';
}

bool canPlaceWord(char grid[GS][GS], const std::string& word,
                   int row, int col, int dir) {

    if (dir == HORIZONTAL && col + word.size() > GS) return false;
    if (dir == VERTICAL && row + word.size() > GS) return false;

    for (int i = 0; i < (int)word.size(); i++) {
        int r = row + (dir == VERTICAL ? i : 0);
        int c = col + (dir == HORIZONTAL ? i : 0);

        if (grid[r][c] != '.' && grid[r][c] != word[i])
            return false;
    }

    return true;
}

void placeWord(char grid[GS][GS],
               std::vector<PlacedWord>& placed,
               const std::string& word,
               int row, int col, int dir) {

    for (int i = 0; i < (int)word.size(); i++) {
        int r = row + (dir == VERTICAL ? i : 0);
        int c = col + (dir == HORIZONTAL ? i : 0);
        grid[r][c] = word[i];
    }

    placed.push_back({word, row, col, dir});
}

bool placeFirstWord(char grid[GS][GS],
                    std::vector<PlacedWord>& placed,
                    const std::string& word) {

    int row = GS / 2;
    int col = (GS - word.size()) / 2;

    placeWord(grid, placed, word, row, col, HORIZONTAL);
    return true;
}

bool tryPlaceWord(char grid[GS][GS],
                  std::vector<PlacedWord>& placed,
                  const std::string& word) {

    for (auto& p : placed) {
        for (int i = 0; i < (int)word.size(); i++) {
            for (int j = 0; j < (int)p.word.size(); j++) {

                if (word[i] != p.word[j]) continue;

                int dir = (p.direction == HORIZONTAL) ? VERTICAL : HORIZONTAL;

                int r = p.row + (p.direction == VERTICAL ? j : 0);
                int c = p.col + (p.direction == HORIZONTAL ? j : 0);

                int sr = r - (dir == VERTICAL ? i : 0);
                int sc = c - (dir == HORIZONTAL ? i : 0);

                if (sr < 0 || sc < 0) continue;

                if (canPlaceWord(grid, word, sr, sc, dir)) {
                    placeWord(grid, placed, word, sr, sc, dir);
                    return true;
                }
            }
        }
    }

    return false;
}

std::vector<PlacedWord> generatePuzzle(
    char grid[GS][GS],
    const std::vector<std::string>& words) {

    std::vector<PlacedWord> placed;

    if (words.empty()) return placed;

    int longest = 0;
    for (int i = 1; i < (int)words.size(); i++)
        if (words[i].size() > words[longest].size())
            longest = i;

    placeFirstWord(grid, placed, words[longest]);

    for (int i = 0; i < (int)words.size(); i++) {
        if (i == longest) continue;
        tryPlaceWord(grid, placed, words[i]);
    }

    return placed;
}