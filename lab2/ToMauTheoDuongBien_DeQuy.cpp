#include <GL/glut.h>
#include <fstream>
#include <vector>
#include <cmath>
#include <iostream>
using namespace std;

struct Point {
    int x, y;
};

vector<vector<Point>> polygons; // Lưu nhiều đa giác
int winWidth = 800, winHeight = 600;
float fillColor[3] = {1.0f, 0.0f, 0.0f};     // Màu tô: đỏ
float boundaryColor[3] = {0.0f, 0.0f, 0.0f}; // Màu biên: đen

// ======== VẼ PIXEL ========
void putPixel(int x, int y, float color[3]) {
    glColor3fv(color);
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
    glFlush();
    glFinish(); // bắt buộc để buffer được cập nhật ngay
}

// ======== LẤY MÀU PIXEL ========
void getPixel(int x, int y, float color[3]) {
    glReadPixels(x, y, 1, 1, GL_RGB, GL_FLOAT, color);
}

// ======== SO SÁNH MÀU ========
bool isSameColor(float c1[3], float c2[3]) {
    return fabs(c1[0] - c2[0]) < 0.01 &&
           fabs(c1[1] - c2[1]) < 0.01 &&
           fabs(c1[2] - c2[2]) < 0.01;
}

// ======== THUẬT TOÁN TÔ MÀU THEO ĐƯỜNG BIÊN (ĐỆ QUY) ========
void boundaryFillRecursive(int x, int y) {
    float current[3];
    getPixel(x, y, current);

    // Nếu pixel không phải là biên và chưa tô
    if (!isSameColor(current, boundaryColor) && !isSameColor(current, fillColor)) {
        putPixel(x, y, fillColor);

        // Gọi đệ quy 4 hướng
        boundaryFillRecursive(x + 1, y);
        boundaryFillRecursive(x - 1, y);
        boundaryFillRecursive(x, y + 1);
        boundaryFillRecursive(x, y - 1);
    }
}

// ======== VẼ ĐA GIÁC ========
void drawPolygon(const vector<Point> &poly) {
    glBegin(GL_LINE_LOOP);
    for (auto &p : poly) glVertex2i(p.x, p.y);
    glEnd();
}

// ======== ĐỌC FILE DỮ LIỆU ========
void readDataFromFile(const string &filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cerr << "Không thể mở file dữ liệu!\n";
        exit(1);
    }
    int nPolygons;
    fin >> nPolygons;
    for (int i = 0; i < nPolygons; i++) {
        int n;
        fin >> n;
        vector<Point> poly;
        for (int j = 0; j < n; j++) {
            Point p;
            fin >> p.x >> p.y;
            poly.push_back(p);
        }
        polygons.push_back(poly);
    }
    fin.close();
}

// ======== SỰ KIỆN CLICK CHUỘT ========
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int winY = winHeight - y; // đảo trục y
        cout << "Tô tại điểm: (" << x << ", " << winY << ")\n";
        boundaryFillRecursive(x, winY);
    }
}

// ======== HIỂN THỊ ========
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0, 0, 0); // Màu biên: đen
    for (auto &poly : polygons)
        drawPolygon(poly);
    glFlush();
}

// ======== KHỞI TẠO ========
void init() {
    glClearColor(1, 1, 1, 1); // Nền trắng
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, winWidth, 0, winHeight);
}

// ======== MAIN ========
int main(int argc, char **argv) {
    readDataFromFile("ToPolygon.txt"); 

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(winWidth, winHeight);
    glutCreateWindow("To mau theo duong bien - De quy - Doc tu file");
    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMainLoop();
    return 0;
}
