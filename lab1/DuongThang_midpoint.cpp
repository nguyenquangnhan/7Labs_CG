// File: line_midpoint_fixed.cpp
// Compile (Windows + MinGW/msys2): g++ line_midpoint_fixed.cpp -o line.exe -lfreeglut -lopengl32 -lglu32
// Chạy: ./line.exe
#include <GL/glut.h>
#include <vector>
#include <string>
#include <cmath>
#include <iostream>

// Window size
const int WIN_W = 800;
const int WIN_H = 600;

// Lưu các đoạn đã vẽ
struct Line { int x1, y1, x2, y2; };
std::vector<Line> lines;

// trạng thái click
bool waitingFirst = true;
int sx, sy; // điểm bắt đầu tạm thời (ở hệ tọa độ OpenGL)

// -------------------- tiện ích vẽ chữ (hiển thị toạ độ trên màn hình) --------------------
void drawText(int x, int y, const std::string &s) {
    // glRasterPos2i lấy tọa độ theo hệ toạ độ đã thiết lập bằng gluOrtho2D (pixel)
    glRasterPos2i(x, y);
    for (char c : s) glutBitmapCharacter(GLUT_BITMAP_8_BY_13, (int)c);
}

// -------------------- vẽ trục tọa độ --------------------
void drawAxes() {
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_LINES);
      // trục X
      glVertex2i(0, WIN_H/2);
      glVertex2i(WIN_W, WIN_H/2);
      // trục Y
      glVertex2i(WIN_W/2, 0);
      glVertex2i(WIN_W/2, WIN_H);
    glEnd();
}

// -------------------- Hàm Midpoint/Bresenham tổng quát cho mọi hướng --------------------
// Đây là biến thể chuẩn (swap nếu steep, ensure x0<=x1), tương đương Midpoint/Bresenham tổng quát.
// Nó sẽ vẽ đúng khi x1>x0 hoặc x1<x0, dy dương/âm, và khi |slope|>1 hoặc <1.
void drawLineMidpointGeneral(int x0, int y0, int x1, int y1) {
    bool steep = abs(y1 - y0) > abs(x1 - x0);
    if (steep) { // nếu dốc đứng (|dy|>|dx|) -> hoán đổi x,y để xử lý giống trường hợp nhẹ
        std::swap(x0, y0);
        std::swap(x1, y1);
    }

    // đảm bảo duyệt từ trái sang phải (x0 <= x1). Nếu không, đổi hai điểm.
    if (x0 > x1) {
        std::swap(x0, x1);
        std::swap(y0, y1);
    }

    int dx = x1 - x0;
    int dy = abs(y1 - y0);
    int err = dx / 2;               // biến lỗi (integer) - tương tự midpoint decision
    int ystep = (y0 < y1) ? 1 : -1; // y tăng hay giảm
    int y = y0;

    glBegin(GL_POINTS);
    for (int x = x0; x <= x1; ++x) {
        if (steep) {
            // nếu đã swap trước đó, nhớ plot lại theo (y,x)
            glVertex2i(y, x);
        } else {
            glVertex2i(x, y);
        }
        err -= dy;
        if (err < 0) {
            y += ystep;
            err += dx;
        }
    }
    glEnd();
}

// -------------------- vẽ điểm nhỏ (đánh dấu điểm click) --------------------
void drawMarker(int x, int y) {
    const int s = 3;
    glBegin(GL_QUADS);
      glVertex2i(x - s, y - s);
      glVertex2i(x + s, y - s);
      glVertex2i(x + s, y + s);
      glVertex2i(x - s, y + s);
    glEnd();
}

// -------------------- callback vẽ lại màn hình --------------------
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // vẽ trục
    drawAxes();

    // vẽ tất cả đoạn đã lưu (màu đen)
    glColor3f(0.0f, 0.0f, 0.0f);
    for (auto &L : lines) {
        drawLineMidpointGeneral(L.x1, L.y1, L.x2, L.y2);
    }

    // vẽ marker và toạ độ các điểm (nếu đang chờ click thứ 2, hiện marker đầu)
    glColor3f(1.0f, 0.0f, 0.0f);
    if (!waitingFirst) {
        drawMarker(sx, sy);
        drawText(sx + 6, sy + 6, "Start: (" + std::to_string(sx) + "," + std::to_string(sy) + ")");
    }

    // vẽ toạ độ của tất cả endpoint gần đó để dễ kiểm tra
    glColor3f(0.0f, 0.0f, 1.0f);
    for (auto &L : lines) {
        drawMarker(L.x1, L.y1);
        drawMarker(L.x2, L.y2);
        drawText(L.x1 + 6, L.y1 + 6, "(" + std::to_string(L.x1) + "," + std::to_string(L.y1) + ")");
        drawText(L.x2 + 6, L.y2 + 6, "(" + std::to_string(L.x2) + "," + std::to_string(L.y2) + ")");
    }

    glFlush();
}

// -------------------- xử lý sự kiện chuột --------------------
void mouseHandler(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        // chuyển tọa độ màn hình (y tăng xuống) -> OpenGL: y từ dưới lên
        int ogl_y = WIN_H - y;
        int ogl_x = x;

        if (waitingFirst) {
            // lưu điểm bắt đầu
            sx = ogl_x; sy = ogl_y;
            waitingFirst = false;
            std::cout << "Diem dau: (" << sx << "," << sy << ")\n";
        } else {
            // điểm kết thúc -> lưu đoạn
            int ex = ogl_x, ey = ogl_y;
            lines.push_back({sx, sy, ex, ey});
            waitingFirst = true;
            std::cout << "Diem cuoi: (" << ex << "," << ey << ") -> Vet duong\n";
        }
        // yêu cầu vẽ lại cửa sổ
        glutPostRedisplay();
    }
}

// -------------------- main --------------------
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutCreateWindow("Midpoint (general) - Ve duong thang voi click chuot");

    // thiết lập hệ toạ độ pixel: (0,0) ở góc trái dưới -> (WIN_W, WIN_H) ở phải trên
    gluOrtho2D(0, WIN_W, 0, WIN_H);

    // nền trắng
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glutDisplayFunc(display);
    glutMouseFunc(mouseHandler);

    glutMainLoop();
    return 0;
}
