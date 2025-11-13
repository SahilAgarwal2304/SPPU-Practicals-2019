#include <iostream>
#include <graphics.h>
using namespace std;

void ddaline(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = max(abs(dx), abs(dy));
    float xinc = (float)dx / steps;
    float yinc = (float)dy / steps;
    float x = x1, y = y1;

    for (int i = 0; i <= steps; i++) {
        putpixel(x, y, 12);
        x += xinc;
        y += yinc;
    }
}

void plotpoints(int xc, int yc, int x, int y) {
    putpixel(xc + x, yc + y, 12);
    putpixel(xc - x, yc + y, 12);
    putpixel(xc + x, yc - y, 12);
    putpixel(xc - x, yc - y, 12);
    putpixel(xc + y, yc + x, 12);
    putpixel(xc - y, yc + x, 12);
    putpixel(xc + y, yc - x, 12);
    putpixel(xc - y, yc - x, 12);
}

void bresenham(float xc, float yc, float r) {
    int x = 0, y = r;
    int d = 3 - 2 * r;
    plotpoints(xc, yc, x, y);
    
    while (x <= y) {
        if (d < 0) {
            d += 4 * x + 6;
        } else {
            y--;
            d += 4 * (x - y) + 10;
        }
        x++;
        plotpoints(xc, yc, x, y);
    }
}

int main() {
    initwindow(1436, 864, "Pattern");
    //OuterCircle
    bresenham(150,150,250);
    //Triangle
    ddaline(125+150, 1.732 * 125+150, -125+150, 1.732 * 125+150);
	ddaline(-125+150, 1.732 * 125+150, 150,150+ -1.732 * 125);
	ddaline(150, -1.732 * 125+150,150+ 125,150+ 1.732 * 125);
	//InnerCircle
	
    getch();
    return 0;
}

