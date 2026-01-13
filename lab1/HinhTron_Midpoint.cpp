#include <GL/glut.h>
#include <cmath>
#include <iostream>
#include <vector>
using namespace std;

// ===================== CẤU TRÚC LƯU DỮ LIỆU =====================
struct Circle {
    int xc, yc, r;
};
vector<Circle> circles;

int xc, yc;             // tâm tạm thời
bool firstClick = true; // theo dõi trạng thái click

// ===================== VẼ TRỤC TỌA ĐỘ =====================
void drawAxes() {
    glColor3f(0.7, 0.7, 0.7); // màu xám
    glBegin(GL_LINES);
    glVertex2i(0, 250); glVertex2i(500, 250); // trục X
    glVertex2i(250, 0); glVertex2i(250, 500); // trục Y
    glEnd();
}

// ===================== HÀM VẼ 8 ĐIỂM ĐỐI XỨNG =====================
void put8pixel(int xc, int yc, int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc + y, yc + x);
    glVertex2i(xc - y, yc + x);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc - x, yc - y);
    glVertex2i(xc - y, yc - x);
    glVertex2i(xc + y, yc - x);
    glVertex2i(xc + x, yc - y);
    glEnd();
}

// ===================== THUẬT TOÁN MIDPOINT VẼ ĐƯỜNG TRÒN =====================
void drawCircleMidpoint(int xc, int yc, int r) {
    int x = 0, y = r;
    float p = 1.25 - r; // p = 5/4 - r
    // Bắt đầu vòng lặp cho tới khi x > y
    while (x <= y) {
        put8pixel(xc, yc, x, y); // vẽ 8 điểm đối xứng
        if (p < 0) {
            p += 2 * x + 3; // chọn điểm S
        } else {
            p += 2 * (x - y) + 5; // chọn điểm P
            y--;
        }
        x++;
    }
}

// ===================== XỬ LÝ CLICK CHUỘT =====================
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int px = x;
        int py = 500 - y; // đảo trục Y cho đúng hướng đồ họa
        if (firstClick) {
            xc = px; yc = py;
            cout << "Tâm: (" << xc << ", " << yc << ")\n";
            firstClick = false;
        } else {
            // Tính bán kính từ khoảng cách 2 điểm
            int r = sqrt(pow(px - xc, 2) + pow(py - yc, 2));
            cout << "Bán kính: " << r << endl;
            circles.push_back({xc, yc, r});
            firstClick = true;
            glutPostRedisplay(); // vẽ lại
        }
    }
}

// ===================== HÀM HIỂN THỊ =====================
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawAxes();
    glColor3f(0, 0, 0); // màu đen
    for (auto &c : circles)
        drawCircleMidpoint(c.xc, c.yc, c.r);
    glFlush();
}

// ===================== MAIN =====================
int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Ve hinh tron - Midpoint Circle Algorithm");
    gluOrtho2D(0, 500, 0, 500); // hệ tọa độ từ (0,0) đến (500,500)
    glClearColor(1, 1, 1, 1);   // nền trắng

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMainLoop();
    return 0;
}
