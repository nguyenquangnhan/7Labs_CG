#include <GL/glut.h>
#include <cmath>
#include <iostream>
using namespace std;

int winWidth = 800, winHeight = 600;

// ===== Vẽ trục tọa độ =====
void drawAxes() {
    glColor3f(0.7, 0.7, 0.7);
    glBegin(GL_LINES);
    // trục X
    glVertex2i(0, winHeight / 2);
    glVertex2i(winWidth, winHeight / 2);
    // trục Y
    glVertex2i(winWidth / 2, 0);
    glVertex2i(winWidth / 2, winHeight);
    glEnd();
}

// ===== Vẽ pixel (chấm điểm tại tọa độ thực) =====
void putPixel(float x, float y) {
    glBegin(GL_POINTS);
    glVertex2f(x, y);
    glEnd();
}

// ===== Parabol: y = a*(x - x0)^2 + y0 =====
void drawParabola(float x0, float y0, float a) {
    glColor3f(1, 0, 0); // đỏ
    glBegin(GL_POINTS);
    for (float x = -200; x <= 200; x += 0.5) {
        float y = a * x * x;
        glVertex2f(winWidth / 2 + x + x0, winHeight / 2 + y + y0);
    }
    glEnd();
}

// ===== Hyperbol: y = a / x (hoặc y^2/a^2 - x^2/b^2 = 1) =====
void drawHyperbola(float x0, float y0, float a, float b) {
    glColor3f(0, 0.5, 1); // xanh dương
    glBegin(GL_POINTS);
    for (float x = -200; x <= -1; x += 0.5) {
        float y = sqrt((x * x * b * b / a / a) + b * b);
        glVertex2f(winWidth / 2 + x + x0, winHeight / 2 + y + y0);
        glVertex2f(winWidth / 2 + x + x0, winHeight / 2 - y + y0);
    }
    for (float x = 1; x <= 200; x += 0.5) {
        float y = sqrt((x * x * b * b / a / a) + b * b);
        glVertex2f(winWidth / 2 + x + x0, winHeight / 2 + y + y0);
        glVertex2f(winWidth / 2 + x + x0, winHeight / 2 - y + y0);
    }
    glEnd();
}

// ===== Hàm sin(x) =====
void drawSin(float amplitude, float freq) {
    glColor3f(0, 1, 0); // xanh lá
    glBegin(GL_POINTS);
    for (float x = -400; x <= 400; x += 0.5) {
        float y = amplitude * sin(freq * x * 3.14159 / 180);
        glVertex2f(winWidth / 2 + x, winHeight / 2 + y);
    }
    glEnd();
}

// ===== Hàm cos(x) =====
void drawCos(float amplitude, float freq) {
    glColor3f(1, 0, 1); // tím
    glBegin(GL_POINTS);
    for (float x = -400; x <= 400; x += 0.5) {
        float y = amplitude * cos(freq * x * 3.14159 / 180);
        glVertex2f(winWidth / 2 + x, winHeight / 2 + y);
    }
    glEnd();
}

// ===== Vẽ toàn bộ hình =====
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawAxes();

    // Gọi các đường cong
    drawParabola(0, 0, 0.02);    // Parabol (đỏ)
    drawHyperbola(0, 0, 40, 40); // Hyperbol (xanh dương)
    drawSin(40, 1);               // Sin (xanh lá)
    drawCos(40, 1);               // Cos (tím)

    glFlush();
}

// ===== Khởi tạo OpenGL =====
void myInit() {
    glClearColor(1.0, 1.0, 1.0, 1.0); // nền trắng
    glColor3f(0.0, 0.0, 0.0);
    glPointSize(1.5);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, winWidth, 0, winHeight);
}

// ===== MAIN =====
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(winWidth, winHeight);
    glutCreateWindow("Ve cac duong cong - Parabol, Hyperbol, Sin, Cos");
    myInit();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
