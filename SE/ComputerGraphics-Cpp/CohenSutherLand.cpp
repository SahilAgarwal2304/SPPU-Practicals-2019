#include <graphics.h>
#include <iostream>
using namespace std;

void drawWin() {
    // Draw clipping window
    rectangle(150, 100, 450, 350);
}

void ddaLine(int x1, int y1, int x2, int y2) {
    // DDA algorithm for line drawing
    int dx = x2 - x1, dy = y2 - y1;
    int steps = max(abs(dx), abs(dy));
    float xInc = float(dx) / steps, yInc = float(dy) / steps;
    
    float x = x1, y = y1;
    for (int i = 0; i <= steps; i++) {
        putpixel(x, y, WHITE);  // Plot point
        x += xInc; y += yInc;
    }
}

void setC(int x, int y, char c[4]) {
    // Set region code for clipping
    c[0] = (y < 100) ? '1' : '0';  // Top
    c[1] = (y > 350) ? '1' : '0';  // Bottom
    c[2] = (x > 450) ? '1' : '0';  // Right
    c[3] = (x < 150) ? '1' : '0';  // Left
}

int vis(char c1[4], char c2[4]) {
    // Check line visibility
    for (int i = 0; i < 4; i++) {
        if (c1[i] != '0' || c2[i] == '1') return 0;  // Outside
    }
    for (int i = 0; i < 4; i++) {
        if (c1[i] != c2[i] && c2[i] == '1') return 2;  // Partially inside
    }
    return 1;  // Inside
}

void resetEP(int x1, int y1, int x2, int y2, char c1[4], char c2[4], int &x, int &y) {
    // Reset endpoint for clipped line
    float m = float(y2 - y1) / (x2 - x1);
    if (c1[3] == '1') x = 150;  // Left
    else if (c1[2] == '1') x = 450;  // Right
    else y = (c1[0] == '1') ? 100 : 350;  // Top/Bottom
    if (c1[3] == '1' || c1[2] == '1') y = y1 + m * (x - x1);  // Calculate y
    if (c1[0] == '1' || c1[1] == '1') x = x1 + (y - y1) / m;  // Calculate x
}

int main() {
    int gd = DETECT, gm;
    int x1, y1, x2, y2;
    char c1[4], c2[4];

    initgraph(&gd, &gm, "");

    // Input coordinates
    cout << "Enter x1, y1: ";
    cin >> x1 >> y1;
    cout << "Enter x2, y2: ";
    cin >> x2 >> y2;

    drawWin();  // Draw window
    setC(x1, y1, c1);  // Set region code for p1
    setC(x2, y2, c2);  // Set region code for p2

    int visibility = vis(c1, c2);  // Check visibility
    switch (visibility) {
        case 0: break;  // Line outside window
        case 1: ddaLine(x1, y1, x2, y2); break;  // Inside
        case 2:  // Partially inside
            resetEP(x1, y1, x2, y2, c1, c2, x1, y1);
            resetEP(x2, y2, x1, y1, c2, c1, x2, y2);
            ddaLine(x1, y1, x2, y2);  // Draw clipped line
            break;
    }

    getch();

    return 0;
}

