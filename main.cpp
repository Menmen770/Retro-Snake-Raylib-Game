#include <iostream>  // ספריית קלט/פלט רגילה להודעות קונסול 
#include <raylib.h>  // ספריית raylib לפיתוח משחקים (גרפיקה, קלט, שמע)
#include <deque>     // מיכל סטנדרטי לגוף הנחש 
#include <raymath.h> // כלי עזר מתמטיים של raylib לפעולות

using namespace std;

// הגדרת צבעים למשחק
Color Green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};
Color headColor = {70, 85, 40, 255};

// הגדרת גודל הרשת וגורמי קנה מידה
const float cellSize = 30.0f;   // גודל תא משחק בודד בפיקסלים
int cellCount = 25;            // מספר התאים לרוחב ולגובה
float offset = 75.0f;         // ריווח (Padding) מסביב לרשת המשחק

// משתנה העוקב אחר הזמן שחלף מאז העדכון האחרון
double lastUpdateTime = 0;

// ----------------פונקציות עזר---------------------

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


// --------------------מחלקות-------------------------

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

    void Draw(){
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

    void Update(){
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

    void Reset(){
        body = { Vector2{12.0f, 12.0f}, Vector2{11.0f, 12.0f}, Vector2{10.0f, 12.0f} }; 
        direction = {1.0f, 0.0f}; // אפס לכיוון ימינה (ברירת מחדל)
    }

    /**
      מטפלת בקלט השחקן לשינוי כיוון הנחש.
     בודקת לחיצות על מקשי החיצים. מונעת מהנחש לשנות כיוון מיידית לכיוון
     ההפוך (כדי למנוע התנגשות עצמית מיידית).
     */
    void UpdateDirection(){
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
};


/*    ----------class Food----------
 מייצגת את פריט המזון שהנחש צריך לאכול.
 מנהלת את מיקום המזון ברשת, טעינה/פריקה של טקסטורה, ויצירת 
 מיקומים אקראיים חדשים שאינם על גוף הנחש.
 */
class Food {
public:
    Vector2 position;     // מיקום המזון ברשת
    Texture2D texture;   // הטקסטורה שנטענה מקובץ התמונה

    Food(const deque<Vector2> &snakeBody){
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

    // פורק את הטקסטורה מזיכרון ה-GPU אם היא נטענה בהצלחה.
    ~Food(){
        UnloadTexture(texture);
    }

    /* מציירת את פריט המזון על המסך במיקומו הנוכחי.
    משתמשת ב-DrawTexture כדי לרנדר את התמונה הנטענת בקואורדינטות המסך. */
    void Draw() {
        DrawTexture(texture, offset + position.x * cellSize, offset + position.y* cellSize, WHITE );
    }

    // יוצרת קואורדינטת רשת אקראית בודדת (Vector2).
    Vector2 GenerateRandomCell(){
        int x = GetRandomValue(0, cellCount - 1);
        int y = GetRandomValue(0, cellCount - 1);
        return Vector2{ (float)x, (float)y };
    }

    // יוצרת מיקום אקראי בטוח עבור המזון.
    Vector2 GenerateRandomPos(const deque<Vector2> &snakeBody){
        Vector2 pos = GenerateRandomCell();
        while (ElementInDeque(pos, snakeBody))
        {
            pos = GenerateRandomCell();
        }
        return pos;
    }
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
    bool running = true;  // false == Game Over
    int score = 0;
    Sound eatSound;
    Sound GameOverSound;

    // מאתחל את התקן השמע של raylib וטוען את אפקטי השמע של המשחק.
    Game(): snake(), food(snake.body){
        InitAudioDevice();
        eatSound = LoadSound("Sounds/eat.mp3");
        GameOverSound = LoadSound("Sounds/gameOver.mp3");
    }

    // פורק את אפקטי השמע מהזיכרון וסוגר את התקן השמע של raylib.
    ~Game(){
        UnloadSound(eatSound);
        UnloadSound(GameOverSound);
        CloseAudioDevice();
    }

    // מציירת את האוכל תחילה, ולאחר מכן את הנחש.
    void Draw(){
        food.Draw();
        snake.Draw();
    }

    // מבצעת את מכניקת המשחק הליבה (תנועה והתנגשויות) רק אם הדגל 'running' הוא true.
    void Update(){
        if (running)
        {
            snake.Update(); 
            CheckCollisionWithFood();
            CheckCollisionWithEdges();
            CheckCollisionWithTail();
        }
        
    }

    // בודק אם המזון נמצא בתוך גופו של הנחש
    void CheckCollisionWithFood(){
        if (Vector2Equals(snake.body.front(), food.position)){
            // מחזירים מזון למקום חדש שלא בתוכו של הנחש
            food.position = food.GenerateRandomPos(snake.body);
            snake.addSegment = true;
            score++;
            PlaySound(eatSound);
        }
    }

    // בודקת אם ראש הנחש יצא מגבולות הרשת
    void CheckCollisionWithEdges(){
        // בדיקה והיפוך לקיר ימין/שמאל (ציר X)
    if (snake.body[0].x == cellCount){ 
        snake.body[0].x = 0; 
    }
    if (snake.body[0].x == -1){ 
        snake.body[0].x = cellCount - 1;
    }

    // בדיקה והיפוך לקיר עליון/תחתון (ציר Y)
    if (snake.body[0].y == cellCount){ 
        snake.body[0].y = 0;
    }
    if (snake.body[0].y == -1){ 
        snake.body[0].y = cellCount - 1; 
    }
    }

    // מגדירה את כיוון הנחש בהתאם לקלט השחקן ומגדירה את הדגל 'running' ל-true
    void StartGame(Vector2 newDirection){
        snake.direction = newDirection; // קובע את הכיוון שהשחקן בחר
        running = true; // מפעיל מחדש את לולאת ה-Update
    }

    // מאפסת את מיקומי הנחש והאוכל למצבים התחלתיים, עוצרת את לולאת המשחק
    void GameOver(){
        snake.Reset(); // מאפס את הנחש מיד למיקום ההתחלתי
        food.position = food.GenerateRandomPos(snake.body); // מאפס את האוכל
        running = false; // עוצר את המשחק
        score = 0;
        PlaySound(GameOverSound);
    }

    // בודקת האם ראש הנחש התנגש באחד ממקטעי הזנב שלו.
    void CheckCollisionWithTail(){
        deque<Vector2> headLessBody = snake.body;
        headLessBody.pop_front();
        if (ElementInDeque(snake.body[0], headLessBody))
        {
            GameOver();
        }
        
    }
};


// ----------------------------------
// פונקציה: main
// ----------------------------------
/* נקודת הכניסה הראשית של היישום.
 מאתחלת את חלון raylib, מגדירה את קצב הפריימים, יוצרת את אובייקט Game,
 ונכנסת ללולאת המשחק הראשית לציור ועיבוד אירועים. */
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

        if (game.running)
        {
            // המשחק רץ: עדכון תנועה
            if (evenTriggered(0.1)){
                game.Update();
            }
            game.snake.UpdateDirection();
        } 
        else // המשחק לא רץ (Game Over)
        {
            // התחל מחדש את כיון המשחק בעת לחיצה
            if (IsKeyPressed(KEY_UP)) {
                game.StartGame({0.0f, -1.0f}); 
            }
            else if (IsKeyPressed(KEY_DOWN)) {
                game.StartGame({0.0f, 1.0f});
            }
            else if (IsKeyPressed(KEY_RIGHT)) {
                game.StartGame({1.0f, 0.0f}); 
            }
            // לא בודקים KEY_LEFT
        }

        // --- קטע ציור ---
        ClearBackground(Green); // הגדרת צבע הרקע
        // ציור גבול רשת המשחק
        DrawRectangleLinesEx(Rectangle{offset-5, offset-5, cellSize*cellCount+10, cellSize*cellCount+10}, 5, darkGreen);
        // ציור כותרת המשחק והניקוד
        DrawText("Retro Snake", offset-5, 20, 40, darkGreen);
        DrawText(TextFormat("%i", game.score), offset-5, offset+cellSize*cellCount+10, 40, darkGreen);
        
        if (!game.running)
        {
            // חשוב: השתמש ב-GetScreenWidth() ו-GetScreenHeight() כדי למרכז נכון
            DrawText("GAME OVER!", (GetScreenWidth() / 2) - 100, (GetScreenHeight() / 2) - 160, 60, darkGreen);
            DrawText("PRESS ARROW KEY TO RESTART", (GetScreenWidth() / 2) - 140, (GetScreenHeight() / 2) -100, 25, darkGreen);
        }
    
        game.Draw();   // ציור הנחש והאוכל

        EndDrawing();  // סיום ציור פריימים
    }

    CloseWindow();     // סגירת חלון ופריקת כל משאבי raylib
    return 0;
}
