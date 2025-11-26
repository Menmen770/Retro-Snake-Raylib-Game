#pragma once
#include <raylib.h>
#include <deque>
#include <raymath.h>

using namespace std;

// בודקת האם איבר Vector2 נתון קיים בתוך ה-deque.
bool ElementInDeque(const Vector2 &element, const deque<Vector2> &dq);

// שולטת בקצב ובזמן של עדכוני המשחק 
bool evenTriggered(double interval);
