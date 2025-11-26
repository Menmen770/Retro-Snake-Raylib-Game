#include "game.h"
#include "highscore.h"
#include "constants.h"
#include <raymath.h>
#include <cmath>

Game::Game(): snake(), food(snake.body){
    InitAudioDevice();
    eatSound = LoadSound("Sounds/eat.mp3");
    GameOverSound = LoadSound("Sounds/gameOver.mp3");
    highScores = LoadHighScores();
}

Game::~Game(){
    UnloadSound(eatSound);
    UnloadSound(GameOverSound);
    CloseAudioDevice();
}

void Game::Draw(){
    food.Draw();
    snake.Draw();
}

void Game::Update(){
    if (state == PLAYING)
    {
        snake.Update(); 
        CheckCollisionWithFood();
        CheckCollisionWithEdges();
        CheckCollisionWithTail();
    }
    else if (state == GAME_OVER) {
        gameOverTimer += GetFrameTime();
    }
}

void Game::CheckCollisionWithFood(){
    if (Vector2Equals(snake.body.front(), food.position)){
        food.position = food.GenerateRandomPos(snake.body);
        snake.addSegment = true;
        score++;
        PlaySound(eatSound);
    }
}

void Game::CheckCollisionWithEdges(){
    if (snake.body[0].x == cellCount){ 
        snake.body[0].x = 0; 
    }
    if (snake.body[0].x == -1){ 
        snake.body[0].x = cellCount - 1;
    }
    if (snake.body[0].y == cellCount){ 
        snake.body[0].y = 0;
    }
    if (snake.body[0].y == -1){ 
        snake.body[0].y = cellCount - 1; 
    }
}

void Game::StartGame(){
    snake.Reset();
    state = PLAYING;
    score = 0;
    gameOverTimer = 0.0f;
}

void Game::GameOver(){
    finalScore = score;
    snake.Reset();
    food.position = food.GenerateRandomPos(snake.body);
    gameOverTimer = 0.0f;
    PlaySound(GameOverSound);
    
    if (IsHighScore(finalScore)) {
        state = ENTER_NAME;
        playerName = "";
    } else {
        state = GAME_OVER;
    }
}

void Game::CheckCollisionWithTail(){
    deque<Vector2> headLessBody = snake.body;
    headLessBody.pop_front();
    if (ElementInDeque(snake.body[0], headLessBody))
    {
        GameOver();
    }
}

void Game::DrawGameOverScreen() {
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();
    
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.7f));
    
    const char* gameOverText = "GAME OVER!";
    int titleFontSize = 70;
    int titleWidth = MeasureText(gameOverText, titleFontSize);
    DrawText(gameOverText, (screenWidth - titleWidth) / 2, screenHeight / 2 - 150, titleFontSize, RED);
    
    const char* scoreLabel = "YOUR SCORE:";
    int scoreLabelSize = 30;
    int scoreLabelWidth = MeasureText(scoreLabel, scoreLabelSize);
    DrawText(scoreLabel, (screenWidth - scoreLabelWidth) / 2, screenHeight / 2 - 50, scoreLabelSize, WHITE);
    
    const char* scoreText = TextFormat("%d", finalScore);
    int scoreFontSize = 60;
    int scoreWidth = MeasureText(scoreText, scoreFontSize);
    DrawText(scoreText, (screenWidth - scoreWidth) / 2, screenHeight / 2, scoreFontSize, YELLOW);
    
    const char* instruction1 = "PRESS SPACE TO RESTART";
    int inst1Size = 25;
    int inst1Width = MeasureText(instruction1, inst1Size);
    DrawText(instruction1, (screenWidth - inst1Width) / 2, screenHeight / 2 + 140, inst1Size, GREEN);
    
    const char* instruction2 = "PRESS 'H' TO VIEW HIGH SCORES";
    int inst2Size = 25;
    int inst2Width = MeasureText(instruction2, inst2Size);
    DrawText(instruction2, (screenWidth - inst2Width) / 2, screenHeight / 2 + 180, inst2Size, SKYBLUE);
}

void Game::DrawEnterNameScreen() {
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();
    
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.8f));
    
    const char* title = "NEW HIGH SCORE!";
    int titleSize = 60;
    int titleWidth = MeasureText(title, titleSize);
    
    float pulse = fabs(sin(GetTime() * 3.0f));
    Color pulseColor = {255, 215, 0, (unsigned char)(155 + pulse * 100)};
    DrawText(title, (screenWidth - titleWidth) / 2, screenHeight / 2 - 150, titleSize, pulseColor);
    
    const char* scoreText = TextFormat("SCORE: %d", finalScore);
    int scoreSize = 40;
    int scoreWidth = MeasureText(scoreText, scoreSize);
    DrawText(scoreText, (screenWidth - scoreWidth) / 2, screenHeight / 2 - 60, scoreSize, YELLOW);
    
    const char* instruction = "ENTER YOUR NAME:";
    int instSize = 30;
    int instWidth = MeasureText(instruction, instSize);
    DrawText(instruction, (screenWidth - instWidth) / 2, screenHeight / 2 + 20, instSize, WHITE);
    
    int boxWidth = 400;
    int boxHeight = 60;
    int boxX = (screenWidth - boxWidth) / 2;
    int boxY = screenHeight / 2 + 70;
    
    DrawRectangle(boxX, boxY, boxWidth, boxHeight, DARKGRAY);
    DrawRectangleLines(boxX, boxY, boxWidth, boxHeight, GOLD);
    
    const char* nameText = playerName.c_str();
    int nameSize = 35;
    int nameWidth = MeasureText(nameText, nameSize);
    DrawText(nameText, boxX + 15, boxY + 12, nameSize, WHITE);
    
    if (((int)(GetTime() * 2)) % 2 == 0 && playerName.length() < maxNameLength) {
        DrawText("_", boxX + nameWidth + 15, boxY + 12, nameSize, WHITE);
    }
    
    const char* continueText = "PRESS ENTER TO CONTINUE";
    int contSize = 20;
    int contWidth = MeasureText(continueText, contSize);
    DrawText(continueText, (screenWidth - contWidth) / 2, screenHeight / 2 + 160, contSize, LIGHTGRAY);
}

void Game::DrawHighScoresScreen() {
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();
    
    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.85f));
    
    const char* title = "HIGH SCORES";
    int titleSize = 60;
    int titleWidth = MeasureText(title, titleSize);
    DrawText(title, (screenWidth - titleWidth) / 2, 80, titleSize, GOLD);
    
    DrawLineEx(
        Vector2{(float)(screenWidth / 2 - 200), 160},
        Vector2{(float)(screenWidth / 2 + 200), 160},
        3, GOLD
    );
    
    int startY = 200;
    int spacing = 40;
    
    for (size_t i = 0; i < highScores.size() && i < 10; i++) {
        int yPos = startY + i * spacing;
        
        Color rankColor = LIGHTGRAY;
        if (i == 0) rankColor = GOLD;
        else if (i == 1) rankColor = LIGHTGRAY;
        else if (i == 2) rankColor = {205, 127, 50, 255};
        
        const char* rankText = TextFormat("%d.", i + 1);
        DrawText(rankText, screenWidth / 2 - 200, yPos, 30, rankColor);
        
        if (highScores[i].score > 0) {
            const char* nameText = highScores[i].name.c_str();
            DrawText(nameText, screenWidth / 2 - 150, yPos, 30, rankColor);
            
            const char* scoreText = TextFormat("%d", highScores[i].score);
            int scoreWidth = MeasureText(scoreText, 30);
            DrawText(scoreText, screenWidth / 2 + 150 - scoreWidth, yPos, 30, rankColor);
            
            if (highScores[i].score == finalScore && 
                highScores[i].name == playerName && 
                gameOverTimer < 5.0f) {
                float pulse = fabs(sin(GetTime() * 4.0f));
                DrawText("<-- NEW!", screenWidth / 2 + 160, yPos, 25, Fade(YELLOW, 0.5f + pulse * 0.5f));
            }
        } else {
            DrawText("---", screenWidth / 2 - 150, yPos, 30, DARKGRAY);
            DrawText("0", screenWidth / 2 + 150, yPos, 30, DARKGRAY);
        }
    }
    
    const char* backText = "PRESS SPACE OR ESC TO RETURN";
    int backSize = 25;
    int backWidth = MeasureText(backText, backSize);
    DrawText(backText, (screenWidth - backWidth) / 2, screenHeight - 80, backSize, GREEN);
}
