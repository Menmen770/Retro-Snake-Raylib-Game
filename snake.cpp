#include "snake.h"
#include <raymath.h>
#include "utils.h"

void Snake::Draw(){
    for (unsigned int i = 0; i < body.size(); i++)
    {
        float x = body[i].x;
        float y = body[i].y;
        // חישוב מיקום המסך עבור המקטע הנוכחי
        Rectangle segment = Rectangle{ offset + x * cellSize, offset + y * cellSize, (float)cellSize, (float)cellSize };
        
        // צביעת הנחש ראש וגוף
        if (i == 0) {
            DrawRectangleRounded(segment, 0.7f, 6, headColor); 
        } else {
            DrawRectangleRounded(segment, 0.5f, 6, darkGreen);
        }
    }
}

void Snake::Update(){
    // דוחף ראש חדש בהתאם לכיוון
    Vector2 newHead = Vector2Add(body.front(), direction);
    body.push_front(newHead);

    if (addSegment == true)
    {
        // אם אכלנו - לא מורידים זנב (כך הנחש גדל) ואז מאפסים את הדגל
        addSegment = false;
    } else {
        body.pop_back();
    }
}

void Snake::Reset(){
    body = { Vector2{12.0f, 12.0f}, Vector2{11.0f, 12.0f}, Vector2{10.0f, 12.0f} }; 
    direction = {1.0f, 0.0f}; // אפס לכיוון ימינה (ברירת מחדל)
}

void Snake::UpdateDirection(){
    if (IsKeyPressed(KEY_UP) && direction.y != 1.0f) {
        direction = { 0.0f, -1.0f };
    }
    else if (IsKeyPressed(KEY_DOWN) && direction.y != -1.0f) {
        direction = { 0.0f, 1.0f };
    }
    else if (IsKeyPressed(KEY_LEFT) && direction.x != 1.0f) {
        direction = { -1.0f, 0.0f };
    }
    else if (IsKeyPressed(KEY_RIGHT) && direction.x != -1.0f) {
        direction = { 1.0f, 0.0f };
    }
}
