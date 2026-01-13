#include <GL/glut.h>
#include <iostream>
#include <vector>
#include <cmath>

// =================== CẤU TRÚC DỮ LIỆU ===================
struct Line {
    int x1, y1, x2, y2;
};
std::vector<Line> lines; // lưu các đoạn đã vẽ

int x_start, y_start;
bool firstClick = true;

// =================== VẼ TRỤC TỌA ĐỘ ===================
void drawAxes() {
    glColor3f(0.7, 0.7, 0.7); // màu xám
    glBegin(GL_LINES);
    // trục X
    glVertex2i(0, 250);
    glVertex2i(500, 250);
    // trục Y
    glVertex2i(250, 0);
    glVertex2i(250, 500);
    glEnd();
}

// =================== THUẬT TOÁN BRESENHAM ===================
void drawLineBresenham(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;  // hướng đi theo x
    int sy = (y1 < y2) ? 1 : -1;  // hướng đi theo y
    int err = dx - dy;            // biến quyết định

    glBegin(GL_POINTS);
    while (true) {
        glVertex2i(x1, y1); // vẽ điểm hiện tại
        if (x1 == x2 && y1 == y2) break; // kết thúc khi tới điểm cuối
        int e2 = 2 * err;
        if (e2 > -dy) { // đi ngang
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {  // đi chéo
            err += dx;
            y1 += sy;
        }
    }
    glEnd();
}

// =================== HÀM XỬ LÝ SỰ KIỆN CHUỘT ===================
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        if (firstClick) {
            // Click 1: điểm đầu
            x_start = x;
            y_start = 500 - y; // đảo trục y
            std::cout << "[Diem dau] (" << x_start << "," << y_start << ")\n";
            firstClick = false;
        } else {
            // Click 2: điểm cuối
            int x_end = x;
            int y_end = 500 - y;
            std::cout << "[Diem cuoi] (" << x_end << "," << y_end << ")\n";

            // Lưu đoạn thẳng
            lines.push_back({x_start, y_start, x_end, y_end});
            firstClick = true;
            glutPostRedisplay(); // yêu cầu vẽ lại màn hình
        }
    }
}

// =================== HÀM HIỂN THỊ ===================
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawAxes();

    glColor3f(0, 0, 0); // màu đen cho đường thẳng
    for (auto &L : lines) {
        drawLineBresenham(L.x1, L.y1, L.x2, L.y2);
    }

    glFlush();
}

// =================== MAIN ===================
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Ve duong thang Bresenham - Click chuot");

    gluOrtho2D(0, 500, 0, 500); // hệ tọa độ

    glClearColor(1, 1, 1, 1); // nền trắng

    glutDisplayFunc(display);
    glutMouseFunc(mouse);

    glutMainLoop();
    return 0;
}
