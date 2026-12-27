#include "raylib.h"
#include <string>
using namespace std;

int main()
{
    int WindowWidth = 800;
    int WindowHeight = 400;
    int ClickerGameProgress = 0;
    string ProgressBarSizeText = "0";
    InitWindow(WindowWidth, WindowHeight, "DanBoh01 Clicker");

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("DanBoh01 Clicker!", 280, 20, 30, DARKGRAY);
        DrawRectangle(0, 70, WindowWidth, 50, DARKGRAY);

        DrawRectangle(0, 70, ClickerGameProgress, 50, GREEN);

        //button engine
        DrawRectangle(300, 200, WindowWidth - (300 * 2), 50, DARKBLUE);
        int buttonsizeX = WindowWidth - (300 * 2);
        if (GetMouseX() >= 300 &&
            GetMouseY() >= 200 &&
            GetMouseX() <= 300+buttonsizeX &&
            GetMouseY() <= 250) {
                DrawRectangle(300, 200, buttonsizeX, 50, DARKGREEN);
                if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) == true) {
                    DrawRectangle(300, 200, buttonsizeX, 50, GREEN);
                    ProgressBarSizeText = to_string(ClickerGameProgress);
                    
                    if (ClickerGameProgress < WindowWidth) {
                        ClickerGameProgress++;
                    }
                    else {
                        ClickerGameProgress = 0;
                    }
                }
        }
        DrawText(ProgressBarSizeText.c_str(), 10, 80, 30, BLACK);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}