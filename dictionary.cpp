#include "common.cpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

std::vector<WordEntry> loadWords(const std::string& filename) {
    std::vector<WordEntry> entries;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Cannot open file\n";
        return entries;
    }

    std::string line;
    while (std::getline(file, line)) {

        if (line.empty()) continue;

        size_t sep = line.find('|');
        if (sep == std::string::npos) continue;

        WordEntry w;
        w.word = line.substr(0, sep);
        w.clue = line.substr(sep + 1);

        for (char& c : w.word) c = toupper(c);

        bool ok = true;
        for (char c : w.word)
            if (!isalpha(c)) ok = false;

        if (ok) entries.push_back(w);
    }

    return entries;
}