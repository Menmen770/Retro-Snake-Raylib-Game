#pragma once
#include <raylib.h>
#include <deque>
#include "constants.h"
#include "colors.h"

using namespace std;

/*    ----------class Snake----------
 מייצגת את ישות הנחש הנשלטת על ידי השחקן.
 מנהלת את מקטעי גוף הנחש (deque של Vector2), כיוון התנועה, ואת לוגיקת
 הציור, התנועה ושינוי הכיוון.
 */
class Snake {
public:
    deque<Vector2> body = { Vector2{12.0f, 12.0f}, Vector2{11.0f, 12.0f}, Vector2{10.0f, 12.0f} };
    Vector2 direction = {1.0f, 0.0f};  // כיוון התנועה הנוכחי הוא ימינה
    bool addSegment = false;          // הנחש לא אוכל כרגע

    void Draw();
    void Update();
    void Reset();
    void UpdateDirection();
};
