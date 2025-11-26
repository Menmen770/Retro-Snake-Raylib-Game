#include "utils.h"
#include <raylib.h>
#include <deque>
#include <raymath.h>

using namespace std;

// משתנה העוקב אחר הזמן שחלף מאז העדכון האחרון
double lastUpdateTime = 0;

// בודקת האם איבר Vector2 נתון קיים בתוך ה-deque.
bool ElementInDeque(const Vector2 &element, const deque<Vector2> &dq){
    for (size_t i = 0; i < dq.size(); ++i)
    {
        if (Vector2Equals(dq[i], element))
        {
            return true;
        }
    }
    return false;
}

// שולטת בקצב ובזמן של עדכוני המשחק 
bool evenTriggered(double interval){
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}
