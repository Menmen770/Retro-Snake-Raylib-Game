#pragma once
#include <raylib.h>
#include <deque>
#include "constants.h"
#include "utils.h"

using namespace std;

/*    ----------class Food----------
 מייצגת את פריט המזון שהנחש צריך לאכול.
 מנהלת את מיקום המזון ברשת, טעינה/פריקה של טקסטורה, ויצירת 
 מיקומים אקראיים חדשים שאינם על גוף הנחש.
 */
class Food {
public:
    Vector2 position;     // מיקום המזון ברשת
    Texture2D texture;   // הטקסטורה שנטענה מקובץ התמונה

    Food(const deque<Vector2> &snakeBody);
    ~Food();
    void Draw();
    Vector2 GenerateRandomCell();
    Vector2 GenerateRandomPos(const deque<Vector2> &snakeBody);
};
