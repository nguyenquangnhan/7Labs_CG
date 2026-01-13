#include <GL/glut.h>
#include <cmath>
#include <iostream>
#include <vector>
using namespace std;

// ================== CẤU TRÚC LƯU DỮ LIỆU ==================
struct Ecllipse {
    int xc, yc, a, b;
};
vector<Ecllipse> ellipses;

int xc, yc, a, b;
int clickCount = 0;

// ================== VẼ TRỤC TỌA ĐỘ ==================
void drawAxes() {
    glColor3f(0.7, 0.7, 0.7);
    glBegin(GL_LINES);
    glVertex2i(0, 250); glVertex2i(500, 250);
    glVertex2i(250, 0); glVertex2i(250, 500);
    glEnd();
}

// ================== HÀM VẼ 4 ĐIỂM ĐỐI XỨNG ==================
void put4pixel(int xc, int yc, int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);
    glEnd();
}

// ================== THUẬT TOÁN MIDPOINT ELLIPSE ==================
void drawEllipseMidpoint(int xc, int yc, int a, int b) {
    float x = 0, y = b;
    float a2 = a * a;
    float b2 = b * b;

    // ----- Region 1 -----
    float p1 = b2 - a2 * b + 0.25 * a2;
    float dx = 2 * b2 * x;
    float dy = 2 * a2 * y;

    while (dx < dy) {
        put4pixel(xc, yc, x, y);
        if (p1 < 0) {
            x++;
            dx += 2 * b2;
            p1 += dx + b2;
        } else {
            x++; y--;
            dx += 2 * b2;
            dy -= 2 * a2;
            p1 += dx - dy + b2;
        }
    }

    // ----- Region 2 -----
    float p2 = b2 * (x + 0.5) * (x + 0.5) + a2 * (y - 1) * (y - 1) - a2 * b2;
    while (y >= 0) {
        put4pixel(xc, yc, x, y);
        if (p2 > 0) {
            y--;
            dy -= 2 * a2;
            p2 += a2 - dy;
        } else {
            y--; x++;
            dx += 2 * b2;
            dy -= 2 * a2;
            p2 += dx - dy + a2;
        }
    }
}

// ================== HÀM XỬ LÝ CLICK CHUỘT ==================
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int px = x;
        int py = 500 - y;
        clickCount++;

        if (clickCount == 1) {
            xc = px; yc = py;
            cout << "Tâm ellipse: (" << xc << "," << yc << ")\n";
        } else if (clickCount == 2) {
            a = abs(px - xc);
            cout << "Bán trục lớn a = " << a << endl;
        } else if (clickCount == 3) {
            b = abs(py - yc);
            cout << "Bán trục nhỏ b = " << b << endl;

            ellipses.push_back({xc, yc, a, b});
            clickCount = 0; // reset sau khi tạo 1 ellipse
            glutPostRedisplay(); // vẽ lại
        }
    }
}

// ================== HÀM HIỂN THỊ ==================
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawAxes();
    glColor3f(0, 0, 0);
    for (auto &e : ellipses)
        drawEllipseMidpoint(e.xc, e.yc, e.a, e.b);
    glFlush();
}

// ================== MAIN ==================
int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Ve ellipse - Midpoint Ellipse Algorithm");

    gluOrtho2D(0, 500, 0, 500);
    glClearColor(1, 1, 1, 1);

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMainLoop();
    return 0;
}
