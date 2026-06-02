#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

vector<string> words;
vector<string> clues;

void loadDictionary()
{
    ifstream file("data/words.txt");

    string line;

    while (getline(file, line))
    {
        int pos = line.find('|');

        if (pos == string::npos) continue;

        string word = line.substr(0, pos);
        string clue = line.substr(pos + 1);

        words.push_back(word);
        clues.push_back(clue);
    }

    cout << "Loaded words: " << words.size() << endl;
}