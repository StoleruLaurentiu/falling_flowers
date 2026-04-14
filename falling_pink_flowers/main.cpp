#include <raylib.h>
#include <vector>
#include <cmath>

#define PI2 (PI*2.0f)

const int width = 700;
const int height = 400;

int t = 0;
int off = 8;

struct Flower {
    float x, y, bx, r1, r2, spd, fspd, phase;
    int di;
    Color c1, c2;

    Flower() {
        bx = (float)GetRandomValue(0, width);
        x = bx;
        y = (float)GetRandomValue(-200, -20);
        r1 = 8.0f;
        r2 = 5.0f;
        c1 = YELLOW;
        c2 = MAROON;
        spd = (float)GetRandomValue(15, 25);
        fspd = (float)GetRandomValue(5, 10);
        di = GetRandomValue(0, 1);
        phase = ((float)GetRandomValue(0, 1000) / 1000.0f) * PI2;
    }
};

std::vector<Flower> flowers;

void update() {
    t++;
    for (int i = 0; i < flowers.size(); i++) {
        float wave = (float)t / 35.0f + flowers[i].phase;
        float dx1 = flowers[i].bx + sinf(wave) * flowers[i].spd;
        float dx2 = cosf(wave) * (flowers[i].spd / 1.0f);

        flowers[i].x = dx1 + dx2;
        flowers[i].y += flowers[i].fspd / 10.0f;

        if (flowers[i].y > height + 20) {
            flowers[i].y = -20;
            flowers[i].bx = (float)GetRandomValue(0, width);
        }
    }
}

void draw() {
    BeginDrawing();
    ClearBackground(BLUE);

    for (int i = 0; i < flowers.size(); i++) {
        Flower &f = flowers[i];
        if (f.di == 1) {
            DrawCircle(f.x + off, f.y, f.r1, f.c2);
            DrawCircle(f.x - off, f.y, f.r1, f.c2);
            DrawCircle(f.x, f.y + off, f.r1, f.c2);
            DrawCircle(f.x, f.y - off, f.r1, f.c2);
        } else {
            DrawCircle(f.x + off, f.y + off, f.r1, f.c2);
            DrawCircle(f.x + off, f.y - off, f.r1, f.c2);
            DrawCircle(f.x - off, f.y + off, f.r1, f.c2);
            DrawCircle(f.x - off, f.y - off, f.r1, f.c2);
        }
        DrawCircle(f.x, f.y, f.r2, f.c1);
    }
    EndDrawing();
}

int main() {
    InitWindow(width, height, "falling flowers");
    SetTargetFPS(60);

    for (int i = 0; i < 300; i++) {
        flowers.push_back(Flower());
    }

    while (!WindowShouldClose()) {
        update();
        draw();
    }

    CloseWindow();
    return 0;
}
