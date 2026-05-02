#include <graphics.h>
#include "ShapePlayer.h"

void drawPlayerShape(float cx, float cy, int lives, bool hitFlash)
{
    // Outline box
    setcolor(BLACK);
    rectangle(cx - 25, cy - 30, cx + 25, cy + 35);

    // Base color
    int baseColor = GREEN;
    if (hitFlash) baseColor = WHITE;

    setcolor(baseColor);
    setfillstyle(SOLID_FILL, baseColor);

    // Nose / body (Set 2 style)
    bar(cx - 6,  cy - 28, cx + 6,  cy - 20);
    bar(cx - 10, cy - 20, cx + 10, cy - 10);
    bar(cx - 14, cy - 10, cx + 14, cy);

    // Wings
    bar(cx - 25, cy,      cx + 25, cy + 10);
    bar(cx - 20, cy + 10, cx + 20, cy + 20);

    // Tail
    bar(cx - 10, cy + 20, cx + 10, cy + 28);

    // Engine flame
    setfillstyle(SOLID_FILL, YELLOW);
    bar(cx - 5, cy + 28, cx + 5, cy + 35);

    // Damage overlays based on lives
    if (!hitFlash) {
        if (lives == 2) {
            setcolor(LIGHTRED);
            line(cx - 12, cy - 5, cx, cy + 5);
            line(cx + 8,  cy + 2, cx + 16, cy + 10);
        } else if (lives == 1) {
            setcolor(RED);
            line(cx - 14, cy - 10, cx + 6,  cy + 8);
            line(cx + 10, cy - 8,  cx - 6,  cy + 12);
            line(cx - 18, cy + 4,  cx - 4,  cy + 18);

            setcolor(DARKGRAY);
            setfillstyle(SOLID_FILL, DARKGRAY);
            fillellipse(cx - 20, cy - 8, 6, 3);
            fillellipse(cx + 18, cy - 4, 5, 3);
            fillellipse(cx - 10, cy + 2, 4, 2);
        }
    }
}
