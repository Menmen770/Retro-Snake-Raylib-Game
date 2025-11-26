#include <iostream>
#include <raylib.h>
#include "game.h"
#include "utils.h"
#include "colors.h"
#include "constants.h"
#include "highscore.h"

using namespace std;

int main () {
    cout << "=== RUNNING NEW VERSION ===" << endl;

    // מאתחל את חלון המשחק עם גודל וכותרת מחושבים
    InitWindow(2*offset + cellSize * cellCount, 2*offset + cellSize * cellCount , "Retro Snake");
    
    // הוספת לוגו לחלון הפועל:
    Image logoIcon = LoadImage("Graphics/my_game_icon.png"); 
    SetWindowIcon(logoIcon);                               
    UnloadImage(logoIcon);
    SetTargetFPS(60);  // מגדיר את קצב הפריימים הרצוי

    Game game = Game(); // יצירת אובייקט המשחק הראשי

    // לולאת המשחק הראשית: ממשיכה עד שהמשתמש סוגר את החלון
    while (!WindowShouldClose())
    {
        BeginDrawing(); // התחלת ציור פריימים

        // טיפול בקלט
        if (game.state == PLAYING)
        {
            // המשחק רץ: עדכון תנועה
            if (evenTriggered(0.1)){
                game.Update();
            }
            game.snake.UpdateDirection();
            
            // אפשרות לראות High Scores גם בזמן המשחק
            if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_H)) {
                game.state = HIGH_SCORES;
                game.highScores = LoadHighScores();
            }
            else if (IsKeyPressed(KEY_H) && IsKeyDown(KEY_LEFT_CONTROL)) {
                game.state = HIGH_SCORES;
                game.highScores = LoadHighScores();
            }
        }
        else if (game.state == ENTER_NAME)
        {
            // קבלת קלט מקלדת לשם
            int key = GetCharPressed();
            while (key > 0) {
                // רק אותיות, מספרים ורווחים
                if ((key >= 32) && (key <= 125) && (game.playerName.length() < game.maxNameLength)) {
                    game.playerName += (char)key;
                }
                key = GetCharPressed();
            }
            
            // מחיקת תו
            if (IsKeyPressed(KEY_BACKSPACE) && game.playerName.length() > 0) {
                game.playerName.pop_back();
            }
            
            // אישור השם
            if (IsKeyPressed(KEY_ENTER)) {
                if (game.playerName.empty()) {
                    game.playerName = "PLAYER";
                }
                game.highScores = UpdateHighScores(game.playerName, game.finalScore);
                game.state = GAME_OVER;
            }
        }
        else if (game.state == GAME_OVER)
        {
            game.Update(); // עדכון הטיימר
            
            // בדיקת קלט להתחלה מחדש
            if (IsKeyPressed(KEY_SPACE)) {
                game.StartGame(); 
            }
            else if (IsKeyPressed(KEY_H)) {
                game.state = HIGH_SCORES;
                game.highScores = LoadHighScores(); // רענון הציונים
            }
        }
        else if (game.state == HIGH_SCORES)
        {
            // חזרה מדף הציונים
            if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ESCAPE)) {
                // אם הגענו מ-PLAYING, חוזרים ל-PLAYING
                // אם הגענו מ-GAME_OVER, חוזרים ל-GAME_OVER
                if (game.score > 0 && game.finalScore == 0) {
                    game.state = PLAYING;
                } else {
                    game.state = GAME_OVER;
                }
            }
        }

        // --- קטע ציור ---
        ClearBackground(Green); // הגדרת צבע הרקע
        
        // ציור רשת המשחק והאלמנטים הבסיסיים
        DrawRectangleLinesEx(Rectangle{offset-5, offset-5, cellSize*cellCount+10, cellSize*cellCount+10}, 5, darkGreen);
        DrawText("Retro Snake", offset-5, 20, 40, darkGreen);
        DrawText(TextFormat("%i", game.score), offset-5, offset+cellSize*cellCount+10, 40, darkGreen);
        
        game.Draw();   // ציור הנחש והאוכל
        
        // ציור המסכים לפי המצב
        if (game.state == ENTER_NAME)
        {
            game.DrawEnterNameScreen();
        }
        else if (game.state == GAME_OVER)
        {
            game.DrawGameOverScreen();
        }
        else if (game.state == HIGH_SCORES)
        {
            game.DrawHighScoresScreen();
        }

        EndDrawing();  // סיום ציור פריימים
    }

    CloseWindow();     // סגירת חלון ופריקת כל משאבי raylib
    return 0;
}
