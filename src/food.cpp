#include "food.h"
#include <iostream>

using namespace std;

Food::Food(const deque<Vector2> &snakeBody){
    Image image = LoadImage("Graphics/food.png");
    if (image.data == nullptr) {
        cout << "Failed to load image! Using fallback rectangle for food." << endl;
    } else {
        // שינוי גודל התמונה כך שתתאים לגודל תא בודד
        ImageResize(&image, cellSize, cellSize);
        texture = LoadTextureFromImage(image);
        UnloadImage(image);  // פריקת נתוני התמונה לאחר יצירת הטקסטורה
    }
    position = GenerateRandomPos(snakeBody);
}

Food::~Food(){
    UnloadTexture(texture);
}

void Food::Draw() {
    DrawTexture(texture, offset + position.x * cellSize, offset + position.y* cellSize, WHITE );
}

Vector2 Food::GenerateRandomCell(){
    int x = GetRandomValue(0, cellCount - 1);
    int y = GetRandomValue(0, cellCount - 1);
    return Vector2{ (float)x, (float)y };
}

Vector2 Food::GenerateRandomPos(const deque<Vector2> &snakeBody){
    Vector2 pos = GenerateRandomCell();
    while (ElementInDeque(pos, snakeBody))
    {
        pos = GenerateRandomCell();
    }
    return pos;
}
