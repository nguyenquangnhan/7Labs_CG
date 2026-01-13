#include <GL/glut.h>
#include <cmath>
#include <iostream>
#include <vector>

// =================== CẤU TRÚC DỮ LIỆU ===================
struct Circle {
    int xc, yc, r;
};
std::vector<Circle> circles; // danh sách hình tròn đã vẽ

int xc, yc, r;        // tâm và bán kính
bool firstClick = true; // đánh dấu lần click chuột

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

// =================== VẼ 8 ĐIỂM ĐỐI XỨNG ===================
void put8pixel(int xc, int yc, int x, int y) {
    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);
    glVertex2i(xc + y, yc + x);
    glVertex2i(xc - y, yc + x);
    glVertex2i(xc + y, yc - x);
    glVertex2i(xc - y, yc - x);
}

// =================== THUẬT TOÁN BRESENHAM VẼ ĐƯỜNG TRÒN ===================
void drawCircleBresenham(int xc, int yc, int r) {
    int x = 0, y = r;
    int p = 3 - 2 * r; // giá trị quyết định ban đầu

    glBegin(GL_POINTS); // bắt đầu vẽ pixel
    while (x <= y) {
        put8pixel(xc, yc, x, y); // vẽ 8 điểm đối xứng
        if (p < 0) {
            // chọn điểm ngang
            p += 4 * x + 6;
        } else {
            // chọn điểm chéo
            p += 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
    glEnd();
}

// =================== HÀM XỬ LÝ SỰ KIỆN CHUỘT ===================
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        if (firstClick) {
            // Click 1: lấy tâm
            xc = x;
            yc = 500 - y; // đảo trục y
            std::cout << "[Tam] (" << xc << "," << yc << ")\n";
            firstClick = false;
        } else {
            // Click 2: lấy điểm trên đường tròn
            int x2 = x;
            int y2 = 500 - y;
            r = (int) sqrt((x2 - xc) * (x2 - xc) + (y2 - yc) * (y2 - yc));
            std::cout << "[Ban kinh] R = " << r << "\n";

            // Lưu vào danh sách
            circles.push_back({xc, yc, r});

            firstClick = true; // reset để tiếp tục vẽ hình khác
            glutPostRedisplay(); // yêu cầu vẽ lại màn hình
        }
    }
}

// =================== HÀM HIỂN THỊ ===================
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawAxes();

    glColor3f(0, 0, 0); // màu đen cho đường tròn
    for (auto &c : circles) {
        drawCircleBresenham(c.xc, c.yc, c.r);
    }

    glFlush();
}

// =================== MAIN ===================
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Ve hinh tron Bresenham - Click chuot");

    gluOrtho2D(0, 500, 0, 500); // hệ tọa độ

    glClearColor(1, 1, 1, 1); // nền trắng

    glutDisplayFunc(display);
    glutMouseFunc(mouse);

    glutMainLoop();
    return 0;
}
