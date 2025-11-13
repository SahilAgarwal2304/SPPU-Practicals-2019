#include<iostream>
#include<graphics.h>
#include<cmath>
using namespace std;

void ddaLine(int x1, int y1, int x2, int y2)
{
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = max(abs(dx), abs(dy));
    float xinc = dx / (float)steps;
    float yinc = dy / (float)steps;
    float x = x1;
    float y = y1;

    for(int i = 0; i <= steps; i++)
    {
        putpixel(int(x), int(y), WHITE);
        x += xinc;
        y += yinc;
    }
}

void snow(int x1, int y1, int x2, int y2, int flag)
{
    if(flag == 0)
    {
        ddaLine(x1, y1, x2, y2);
        return;
    }

    float angle = 3.14 / 3;
    int x3 = (2*x1 + x2) / 3, y3 = (2*y1 + y2) / 3;
    int x4 = (x1 + 2*x2) / 3, y4 = (y1 + 2*y2) / 3;
    int x = x3 + (x4 - x3) * cos(angle) + (y4 - y3) * sin(angle);
    int y = y3 - (x4 - x3) * sin(angle) + (y4 - y3) * cos(angle);

    snow(x1, y1, x3, y3, flag - 1);
    snow(x3, y3, x, y, flag - 1);
    snow(x, y, x4, y4, flag - 1);
    snow(x4, y4, x2, y2, flag - 1);
}

int main()
{
    initwindow(1000, 1000);
    snow(150, 100, 350, 100, 4);
    snow(250, 350, 150, 100, 4);
    snow(350, 100, 250, 350, 4);
    getch();
    return 0;
}

