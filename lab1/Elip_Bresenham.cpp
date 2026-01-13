#include <GL/glut.h>
#include <cmath>
#include <iostream>
#include <vector>
using namespace std;

// ====== Cấu trúc lưu thông tin ellipse ======
struct Ecllipse {
    int xc, yc; // tâm
    int a, b;   // bán trục lớn và nhỏ
};

vector<Ecllipse> ellipses; // danh sách các ellipse đã vẽ
int clickCount = 0;
int xc, yc; // lưu tâm ellipse tạm thời

// ====== Vẽ trục tọa độ ======
void drawAxes() {
    glColor3f(0.7, 0.7, 0.7);
    glBegin(GL_LINES);
    // trục X
    glVertex2i(0, 250);
    glVertex2i(500, 250);
    // trục Y
    glVertex2i(250, 0);
    glVertex2i(250, 500);
    glEnd();
}

// ====== Vẽ 4 điểm đối xứng ======
void put4pixel(int xc, int yc, int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);
    glEnd();
}

// ====== Thuật toán Bresenham Ellipse ======
void ellipseBresenham(int xc, int yc, int a, int b) {
    int x = 0;
    int y = b;

    long a2 = (long)a * a;
    long b2 = (long)b * b;

    long d1 = b2 - a2 * b + 0.25 * a2;
    long dx = 2 * b2 * x;
    long dy = 2 * a2 * y;

    while (dx < dy) {
        put4pixel(xc, yc, x, y);
        if (d1 < 0) {
            x++;
            dx += 2 * b2;
            d1 += dx + b2;
        } else {
            x++; y--;
            dx += 2 * b2;
            dy -= 2 * a2;
            d1 += dx - dy + b2;
        }
    }

    long d2 = b2 * (x + 0.5) * (x + 0.5) + a2 * (y - 1) * (y - 1) - a2 * b2;
    while (y >= 0) {
        put4pixel(xc, yc, x, y);
        if (d2 > 0) {
            y--;
            dy -= 2 * a2;
            d2 += a2 - dy;
        } else {
            y--;
            x++;
            dx += 2 * b2;
            dy -= 2 * a2;
            d2 += dx - dy + a2;
        }
    }
}

// ====== Xử lý sự kiện click chuột ======
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int px = x;
        int py = 500 - y; // chuyển hệ tọa độ ngược trục Y

        if (clickCount == 0) {
            xc = px; yc = py;
            cout << "Tâm ellipse: (" << xc << "," << yc << ")\n";
            clickCount = 1;
        } else if (clickCount == 1) {
            int a = abs(px - xc);
            int b = abs(py - yc);
            cout << "a=" << a << ", b=" << b << endl;

            // lưu ellipse mới vào danh sách
            ellipses.push_back({xc, yc, a, b});

            clickCount = 0;
            glutPostRedisplay(); // gọi lại display để vẽ toàn bộ hình
        }
    }
}

// ====== Hàm hiển thị ======
void display() {
    glClear(GL_COLOR_BUFFER_BIT); // xóa nền
    drawAxes();                   // vẽ trục tọa độ
    glColor3f(0, 0, 0);           // màu đen

    // vẽ toàn bộ các ellipse đã lưu
    for (auto &e : ellipses) {
        ellipseBresenham(e.xc, e.yc, e.a, e.b);
    }

    glFlush(); // hiển thị ra màn hình
}

// ====== Khởi tạo môi trường ======
void myInit() {
    glClearColor(1.0, 1.0, 1.0, 1.0); // nền trắng
    glColor3f(0.0, 0.0, 0.0);         // màu vẽ đen
    glPointSize(1.5);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, 500, 0, 500);
}

// ====== Main ======
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Ve Ellipse - Bresenham (giu lai hinh sau khi ve)");
    myInit();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMainLoop();
    return 0;
}
