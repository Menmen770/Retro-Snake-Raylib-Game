#pragma once
#include <raylib.h>
#include <vector>
#include <string>
#include "snake.h"
#include "food.h"
#include "highscore.h"

using namespace std;

// מצבי המשחק
enum GameState {
    PLAYING,
    GAME_OVER,
    HIGH_SCORES,
    ENTER_NAME
};

/*  ----------class Game----------
 מנהלת את לוגיקת המשחק הראשית, המצב והאינטראקציה בין הישויות.
 מטפלת בפעולות לולאת המשחק, בדיקות התנגשות, ניהול ניקוד, טעינת/פריקת
 שמע ולוגיקת Game Over/הפעלה מחדש.
*/
class Game {
public:
    Snake snake;
    Food food;
    GameState state = PLAYING;
    int score = 0;
    int finalScore = 0;
    Sound eatSound;
    Sound GameOverSound;
    vector<HighScoreEntry> highScores;
    float gameOverTimer = 0.0f;
    string playerName = "";
    size_t maxNameLength = 15;

    Game();
    ~Game();
    void Draw();
    void Update();
    void CheckCollisionWithFood();
    void CheckCollisionWithEdges();
    void StartGame();
    void GameOver();
    void CheckCollisionWithTail();
    void DrawGameOverScreen();
    void DrawEnterNameScreen();
    void DrawHighScoresScreen();
};
