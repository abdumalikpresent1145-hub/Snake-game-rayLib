#include <iostream>
#include <vector>
#include <raylib.h>
#include <raymath.h>

using namespace std;

Color green = {173, 255, 47, 255};
Color darkGreen = {43, 100, 24, 255};

int cellSize = 20;
int cellCount = 40;

double lastUpdateTime = 0.0;

bool ElementInArray(Vector2 element, Vector2 array[], int size)
{
    for (int i = 0; i < size; i++) {
        if (Vector2Equals(array[i], element)) {
            return true;
        }
    }
    return false;
}
bool ElementInArray(Vector2 element, const vector<Vector2>& array)
{
    for (const Vector2& item : array) {
        if (Vector2Equals(item, element)) {
            return true;
        }
    }
    return false;
}
bool eventTriggered(double interval)
{
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval) {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

class Snake {
public :
    vector<Vector2> body = {Vector2{6,9}, Vector2{5,9}, Vector2{4,9}};
    Vector2 direction = {1,0};
    bool addSegment = false;

    void Draw() 
    {
        for (unsigned int i = 0; i < body.size(); i++){
            float x = body[i].x;
            float y = body[i].y;
            Rectangle segment = Rectangle{x * cellSize, y * cellSize, (float)cellSize, (float)cellSize};
            DrawRectangleRounded(segment, 0.5f, 6, darkGreen);

        }
    }

    void Update()
    {
        if (addSegment == true) {
            body.insert(body.begin(), Vector2Add(body.front(), direction));
            addSegment = false;
        } else {
            body.pop_back();
            body.insert(body.begin(), Vector2Add(body.front(), direction));
        }
    }
};

class Food {
    public:
        Vector2 position;
        Texture2D texture;

        Food(const vector<Vector2>& snakeBody) {
            Image image = LoadImage("Graphics/food.png");
            texture = LoadTextureFromImage(image);
            UnloadImage(image);
            position = GenerateRandomPos(snakeBody);
        }

        ~Food() {
            UnloadTexture(texture);
        }
        void Draw() 
        {
            DrawTexture(texture, position.x * cellSize, position.y * cellSize, WHITE);
        }
        
        Vector2 GenerateRandomCell()
        {
            float x = GetRandomValue(0, cellCount - 1);
            float y = GetRandomValue(0, cellCount - 1);
            return Vector2{x, y};
        }

        Vector2 GenerateRandomPos(const vector<Vector2>& snakeBody)
        {
            Vector2 position = GenerateRandomCell();
            while(ElementInArray(position, snakeBody)) {
                position = GenerateRandomCell();
            }
            return position;
        }
};

class Game {
    public:
        Snake snake = Snake();
        Food food = Food(snake.body);

        void Update() {
           snake.Update();
           CheckCollisionWithFood();
        }

        void Draw() {
            ClearBackground(green);
            food.Draw();
            snake.Draw();
        }
        void CheckCollisionWithFood() {
            if (Vector2Equals(snake.body.front(), food.position)) {
                snake.body.push_back(snake.body.back());
                food.position = food.GenerateRandomPos(snake.body);
                snake.addSegment = true;
            }
        }
};
int main () {
   cout <<"Start Game" << endl;
   InitWindow(cellSize*cellCount, cellSize*cellCount, "My Game");
   SetTargetFPS(60);

   Game game = Game();
   
   while(WindowShouldClose() == false)
   {
        BeginDrawing();

        if (eventTriggered(0.1)) {
            game.Update();
        }

        if (IsKeyPressed(KEY_UP) && game.snake.direction.y != 1) {
            game.snake.direction = {0, -1};
        }
        else if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1) {
            game.snake.direction = {0, 1};
        }
        else if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1) {
            game.snake.direction = {-1, 0};
        }
        else if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1) {
            game.snake.direction = {1, 0};
        }

        //Drawing
        ClearBackground(green);
        game.food.Draw();
        game.snake.Draw();

        EndDrawing();

   }
   
   
   
   
   CloseWindow();
   return 0;
}