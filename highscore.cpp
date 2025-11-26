#include "highscore.h"
#include <vector>
#include <fstream>
#include <algorithm>

using namespace std;

// טעינת הציונים מהקובץ
vector<HighScoreEntry> LoadHighScores() {
    vector<HighScoreEntry> scores;
    ifstream file("highscores.txt");
    
    if (file.is_open()) {
        string name;
        int score;
        while (scores.size() < 10 && file >> name >> score) {
            scores.push_back(HighScoreEntry(name, score));
        }
        file.close();
    }
    
    // אם אין מספיק ציונים, מוסיפים ריקים
    while (scores.size() < 10) {
        scores.push_back(HighScoreEntry("---", 0));
    }
    
    return scores;
}

// שמירת הציונים לקובץ
void SaveHighScores(const vector<HighScoreEntry>& scores) {
    ofstream file("highscores.txt");
    
    if (file.is_open()) {
        for (const auto& entry : scores) {
            if (entry.score > 0) {
                file << entry.name << " " << entry.score << endl;
            }
        }
        file.close();
    }
}

// עדכון רשימת הציונים עם ציון חדש
vector<HighScoreEntry> UpdateHighScores(string playerName, int newScore) {
    vector<HighScoreEntry> scores = LoadHighScores();
    scores.push_back(HighScoreEntry(playerName, newScore));
    
    // מיון לפי ציון בסדר יורד
    sort(scores.begin(), scores.end(), [](const HighScoreEntry& a, const HighScoreEntry& b) {
        return a.score > b.score;
    });
    
    // שמירה רק של 10 הציונים הגבוהים ביותר
    if (scores.size() > 10) {
        scores.resize(10);
    }
    
    SaveHighScores(scores);
    return scores;
}

// בדיקה האם הציון נכנס לטופ 10
bool IsHighScore(int score) {
    vector<HighScoreEntry> scores = LoadHighScores();
    return score > scores[9].score || scores[9].score == 0;
}
