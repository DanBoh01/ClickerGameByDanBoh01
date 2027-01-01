#include "raylib.h"
#include <string>
#include <iostream>
using namespace std;

int ProgressBarGrowth(int x, int y, int width, int height, int &progress, int limit) {
    DrawRectangle(x, y, width, height, GREEN);

    if (progress < limit) {
        progress++;
    }
    else {
        progress = 0;
    }
    return progress;
}

class ProgressBar {
    
    
public:

    int PBx;
    int PBy;
    int PBw; //width
    int PBh; //height
    int PBp; //progress

    ProgressBar(){
        PBx = 0;
        PBy = 0;
        PBw = 200;
        PBh = 50;
        PBp = 10;
    }

    void Draw() {
        DrawRectangle(PBx, PBy, PBw, PBh, DARKGRAY); //Progress Bar Body
        DrawRectangle(PBx, PBy, PBp, PBh, GREEN); //Progress Bar Progress
    }

    void ResetCheck() {
        if (PBp > PBw) {
            PBp = 0;
        }
    }

};

//trying to make the button structured, so i dont copy the whole thing
void Button(int x, int y, int width, int height) {
    DrawRectangle(x, y, width, height, DARKBLUE);
    
    if (GetMouseX() >= x &&
        GetMouseY() >= y &&
        GetMouseX() <= x + width &&
        GetMouseY() <= y + height) {
        DrawRectangle(x, y, width, height, DARKGREEN);
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) == true) {
            DrawRectangle(x, y, width, height, GREEN);
            // an action, but how?...
            //no clue, but ill test if i can actually place it anywhere
        }
    }
}

int main()
{
    int WindowWidth = 800;
    int WindowHeight = 400;
    int ClickerGameProgress = 0;
    string ProgressBarSizeText = "0";
    string FPS = "FPS: " + to_string(GetFPS());
    InitWindow(WindowWidth, WindowHeight, "DanBoh01 Clicker");

    ProgressBar pb1;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        SetTargetFPS(30);

        
        pb1.PBx = 0;
        pb1.PBy = 350;
        

        pb1.Draw();
        

        DrawText("DanBoh01 Clicker!", 280, 20, 30, DARKGRAY);
        DrawText(FPS.c_str(), 10, 10, 15, DARKGRAY);
        //int GetFPS(void);
        DrawRectangle(0, 70, WindowWidth, 50, DARKGRAY);

        DrawRectangle(0, 70, ClickerGameProgress, 50, GREEN);

        //button 1 engine start 
        DrawRectangle(300, 200, WindowWidth - (300 * 2), 50, DARKBLUE);
        int buttonsizeX = WindowWidth - (300 * 2);
        if (GetMouseX() >= 300 &&
            GetMouseY() >= 200 &&
            GetMouseX() <= 300+buttonsizeX &&
            GetMouseY() <= 250) {
                DrawRectangle(300, 200, buttonsizeX, 50, DARKGREEN);
                if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) == true) {
                    DrawRectangle(300, 200, buttonsizeX, 50, GREEN);
                    /*old action
                    ProgressBarSizeText = to_string(ClickerGameProgress);
                    
                    if (ClickerGameProgress < WindowWidth) {
                        ClickerGameProgress++;
                    }
                    else {
                        ClickerGameProgress = 0;
                    }
                    old action*/
                    //new action
                    //not working properly, darn it
                    ProgressBarSizeText = to_string(ProgressBarGrowth(
                    300, 200, buttonsizeX, 50, ClickerGameProgress, WindowWidth
                    ));

                   
                    cout << "Old: " << pb1.PBp << "\n";
                    pb1.PBp = pb1.PBp+1;
                    cout << "New: " << pb1.PBp << "\n";
                    pb1.ResetCheck();

                }
        }
        //buton 1 engine end

        //button 2 engine start
        DrawRectangle(300, 300, WindowWidth - (300 * 2), 50, DARKBLUE);
        if (GetMouseX() >= 300 &&
            GetMouseY() >= 300 &&
            GetMouseX() <= 300 + buttonsizeX &&
            GetMouseY() <= 350) {
            DrawRectangle(300, 300, buttonsizeX, 50, DARKGREEN);
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) == true) {
                DrawRectangle(300, 300, buttonsizeX, 50, GREEN);
                ProgressBarSizeText = to_string(ClickerGameProgress);

                if (ClickerGameProgress < WindowWidth) {
                    ClickerGameProgress++;
                }
                else {
                    ClickerGameProgress = 0;
                }
            }
        }
        //button 2 engine end
        DrawText(ProgressBarSizeText.c_str(), 10, 80, 30, BLACK);
        FPS = "FPS: " + to_string(GetFPS());

        Button(700, 300, 50, 50); // the button

        
        

        EndDrawing();
    }

    CloseWindow();
    return 0;
}