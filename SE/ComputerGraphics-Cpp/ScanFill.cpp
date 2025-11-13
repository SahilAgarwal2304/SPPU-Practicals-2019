#include <iostream>
#include <graphics.h>
using namespace std;

class Shape {
protected:
    int x[6], y[6];
    int n;

public:
    Shape() {
        n = 5;
        x[0] = 100; y[0] = 100;
        x[1] = 200; y[1] = 50;
        x[2] = 250; y[2] = 150;
        x[3] = 150; y[3] = 200;
        x[4] = 50;  y[4] = 150;
        x[5] = x[0]; y[5] = y[0];
    }

    void getBounds(int &left, int &top, int &right, int &bottom);
};

void Shape::getBounds(int &left, int &top, int &right, int &bottom) {
    left = right = x[0];
    top = bottom = y[0];

    for (int i = 0; i < n; i++) {
        if (left > x[i]) left = x[i];
        if (right < x[i]) right = x[i];
        if (top > y[i]) top = y[i];
        if (bottom < y[i]) bottom = y[i];
    }
}

class Polygon : public Shape {
public:
    void findIntersect(float lineY, int intersect[], int &count);
    void drawIntersects(int intersect[], int count, float lineY);
    void drawShape();
};

void Polygon::findIntersect(float lineY, int intersect[], int &count) {
    int x1, x2, y1, y2, temp;
    count = 0;

    for (int i = 0; i < n; i++) {
        x1 = x[i];
        y1 = y[i];
        x2 = x[i + 1];
        y2 = y[i + 1];

        if (y2 < y1) {
            temp = x1;
            x1 = x2;
            x2 = temp;
            temp = y1;
            y1 = y2;
            y2 = temp;
        }

        if (lineY <= y2 && lineY >= y1) {
            int intersectX = ((x2 - x1) * (lineY - y1)) / (y2 - y1);
            intersectX = intersectX + x1;

            if (intersectX <= x[n - 1] && intersectX >= x[0]) {
                intersect[count++] = intersectX;
            }
        }
    }
}

void Polygon::drawIntersects(int intersect[], int count, float lineY) {
    for (int i = 0; i < count - 1; i += 2) {
        delay(100);
        line(intersect[i], lineY, intersect[i + 1], lineY);
    }
}

void Polygon::drawShape() {
    for (int i = 0; i < n; i++) {
        line(x[i], y[i], x[i + 1], y[i + 1]);
    }
    delay(100);
}

int main()
 {
    Polygon p;
    int left, top, right, bottom;
    int intersect[20];
    int count = 0;

    int color = 12;

    initwindow(500, 600);
    cleardevice();

    p.getBounds(left, top, right, bottom);

    cleardevice();
    setcolor(color);

    p.drawShape();

    float lineY = top + 0.01;
    while (lineY <= bottom) {
        p.findIntersect(lineY, intersect, count);
        p.drawIntersects(intersect, count, lineY);
        lineY++;
    }

    closegraph();
    getch();
    return 0;
}

