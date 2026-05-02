#include <graphics.h>
#include "ShapeEnemy.h"

void drawEnemyShape(float cx, float cy, int color)
{
    // Bounding outline
    setcolor(BLACK);
    rectangle(cx - 30, cy - 25, cx + 30, cy + 25);

    // Body fill (RED = 4)
    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);

    // Top wing block
    bar(cx - 20, cy - 20, cx + 20, cy - 10);

    // 2nd layer wings
    bar(cx - 28, cy - 10, cx - 10, cy);
    bar(cx + 10, cy - 10, cx + 28, cy);

    // Center fuselage
    bar(cx - 18, cy - 10, cx + 18, cy + 10);

    // Bottom wings
    bar(cx - 28, cy + 10, cx - 10, cy + 20);
    bar(cx + 10, cy + 10, cx + 28, cy + 20);

    // Bottom block
    bar(cx - 20, cy + 20, cx + 20, cy + 25);
}
