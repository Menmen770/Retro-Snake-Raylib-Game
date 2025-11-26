#pragma once
#include <string>
#include <vector>

using namespace std;

// מבנה לשמירת רשומת שיא
struct HighScoreEntry {
    string name;
    int score;
    
    HighScoreEntry(string n = "---", int s = 0) : name(n), score(s) {}
};

// פונקציות לניהול ציונים
vector<HighScoreEntry> LoadHighScores();
void SaveHighScores(const vector<HighScoreEntry>& scores);
vector<HighScoreEntry> UpdateHighScores(string playerName, int newScore);
bool IsHighScore(int score);
