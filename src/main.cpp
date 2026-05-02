#include <graphics.h>
#include <windows.h>
#include "Game.h"

void makeFullscreen(HWND hwnd) {
    LONG style = GetWindowLong(hwnd, GWL_STYLE);

    style &= ~(WS_CAPTION | WS_THICKFRAME | WS_BORDER |
               WS_MAXIMIZEBOX | WS_MINIMIZEBOX | WS_SYSMENU);

    SetWindowLong(hwnd, GWL_STYLE, style);

    SetWindowPos(hwnd, HWND_TOP,
        0, 0,
        GetSystemMetrics(SM_CXSCREEN),
        GetSystemMetrics(SM_CYSCREEN),
        SWP_FRAMECHANGED | SWP_SHOWWINDOW);
}

int main() {
    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);

    initwindow(screenW, screenH, "Galactic Drift");

    HWND hwnd = GetForegroundWindow();
    makeFullscreen(hwnd);

    Game game(screenW, screenH);
    game.run();

    closegraph();
    return 0;
}
