#include "raylib.h"
#include <string>
#include <functional>
using namespace std;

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
        PBp = 0;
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

class Button {
public:
    int Bx;
    int By;
    int Bw; //width
    int Bh; //height

    Button() {
        Bx = 0;
        By = 0;
        Bw = 50; //width
        Bh = 50;
    }

    function<void()> OnClick;

    void Action() { //testing
        if (OnClick) {
            OnClick();
        }
    }

    void DrawClickable() {
        DrawRectangle(Bx, By, Bw, Bh, DARKGRAY);
        if (GetMouseX() >= Bx &&
            GetMouseY() >= By &&
            GetMouseX() <= Bx + Bw &&
            GetMouseY() <= By + Bh) {
            DrawRectangle(Bx, By, Bw, Bh, GRAY);
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) == true) {
                DrawRectangle(Bx, By, Bw, Bh, LIGHTGRAY);

                Action();//okay it works! but theres another problem.
                //how to be able to put ANYTHING inside action?
            }
        }
        DrawText("Click", Bx + 65, By + 10, 30, BLACK);
    }

    void DrawPushable() {
        DrawRectangle(Bx, By, Bw, Bh, DARKGRAY);
        if (GetMouseX() >= Bx &&
            GetMouseY() >= By &&
            GetMouseX() <= Bx + Bw &&
            GetMouseY() <= By + Bh) {
            DrawRectangle(Bx, By, Bw, Bh, GRAY);
            if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) == true) {
                DrawRectangle(Bx, By, Bw, Bh, LIGHTGRAY);

                Action();//okay it works! but theres another problem.
                //how to be able to put ANYTHING inside action?
            }
        }
        DrawText("Push", Bx+65, By + 10, 30, BLACK);
    }
};

int main()
{
    int WindowWidth = 800;
    int WindowHeight = 400;
    
    SetTargetFPS(30); // FPS Limit

    string ProgressBarSizeText = "0";
    string FPS = "FPS: " + to_string(GetFPS());
    InitWindow(WindowWidth, WindowHeight, "DanBoh01 Clicker");

    ProgressBar pb1;
    Button button1;
    Button btn2;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE); //background color
        
        //text
        DrawText("DanBoh01 Clicker!", 280, 20, 30, DARKGRAY);
        DrawText("alpha 0.2.1", 20, 370, 10, DARKGRAY);
        FPS = "FPS: " + to_string(GetFPS());
        DrawText(FPS.c_str(), 10, 10, 15, DARKGRAY);
        
        //progress bar
        pb1.PBx = 0;
        pb1.PBy = 70;
        pb1.PBw = WindowWidth;
        pb1.PBh = 50;

        pb1.Draw();

        //button 1
        button1.Bx = 300;
        button1.By = 200;
        button1.Bw = WindowWidth - (300 * 2); //width
        button1.Bh = 50;

        button1.DrawPushable();

        button1.OnClick = [&]() {
            ProgressBarSizeText = to_string(pb1.PBp);

            pb1.PBp = pb1.PBp + 1;

            pb1.ResetCheck();
        };

        //button 2
        btn2.Bx = 300;
        btn2.By = 300;
        btn2.Bw = WindowWidth - (300 * 2); //width
        btn2.Bh = 50;

        btn2.DrawClickable();
        
        btn2.OnClick = [&]() {
            ProgressBarSizeText = to_string(pb1.PBp);

            pb1.PBp = pb1.PBp + 1;

            pb1.ResetCheck();
        };

        //textbar progress number
        DrawText(ProgressBarSizeText.c_str(), 10, 80, 30, BLACK);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}