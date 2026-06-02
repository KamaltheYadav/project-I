#pragma once
#include <string>

// Grid size
const int GS = 15;

// Directions
const int HORIZONTAL = 0;
const int VERTICAL = 1;

// Shared struct (USED EVERYWHERE)
struct PlacedWord {
    std::string word;
    int row;
    int col;
    int direction;
};

// Shared dictionary struct
struct WordEntry {
    std::string word;
    std::string clue;
};