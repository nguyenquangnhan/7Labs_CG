#include <GL/glut.h>
#include <iostream>
#include <fstream>
#include <vector>
#include <stack>
#include <cmath>
using namespace std;

int winW = 640, winH = 480;

// ======= Cấu hình màu =======
float fillColor[3]     = {1.0f, 0.0f, 0.0f};   // đỏ
float boundaryColor[3] = {0.0f, 0.0f, 0.0f};   // đen

// ======= Danh sách đa giác =======
vector<vector<pair<int,int>>> polygons;

// ======= Vẽ pixel =======
void putPixel(int x, int y, float color[3]) {
    glColor3fv(color);
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
    glFlush();
    glFinish(); 
}

// ======= Lấy màu 1 điểm =======
void getPixel(int x, int y, float color[3]) {
    glReadPixels(x, y, 1, 1, GL_RGB, GL_FLOAT, color);
}

// ======= So sánh màu =======
bool isSameColor(float c1[3], float c2[3]) {
    return fabs(c1[0]-c2[0]) < 0.01 &&
           fabs(c1[1]-c2[1]) < 0.01 &&
           fabs(c1[2]-c2[2]) < 0.01;
}

// ======= Boundary Fill không đệ quy (phi đệ quy) =======
void boundaryFillStack(int x, int y) {
    stack<pair<int,int>> st;
    st.push({x, y});

    while (!st.empty()) {
        auto [px, py] = st.top();
        st.pop();

        float current[3];
        getPixel(px, py, current);

        // Nếu không phải biên và chưa tô thì tô
        if (!isSameColor(current, boundaryColor) && !isSameColor(current, fillColor)) {
            putPixel(px, py, fillColor);

            // Đẩy 4 điểm lân cận vào stack
            st.push({px+1, py});
            st.push({px-1, py});
            st.push({px, py+1});
            st.push({px, py-1});
        }
    }
}

// ======= Đọc dữ liệu nhiều đa giác từ file =======
void readPolygons(const char* filename) {
    ifstream in(filename);
    if (!in) {
        cout << "Khong the mo file du lieu!\n";
        exit(1);
    }

    int nPolygons;
    in >> nPolygons; // số lượng đa giác

    for (int i = 0; i < nPolygons; i++) {
        int n;
        in >> n; // số đỉnh
        vector<pair<int,int>> poly;
        for (int j = 0; j < n; j++) {
            int x, y;
            in >> x >> y;
            poly.push_back({x, y});
        }
        polygons.push_back(poly);
    }

    in.close();
}

// ======= Vẽ tất cả các đa giác =======
void drawPolygons() {
    glColor3fv(boundaryColor);
    for (auto &poly : polygons) {
        glBegin(GL_LINE_LOOP);
        for (auto &p : poly)
            glVertex2i(p.first, p.second);
        glEnd();
    }
    glFlush();
}

// ======= Callback chuột =======
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int winY = winH - y; // chuyển đổi tọa độ OpenGL
        boundaryFillStack(x, winY);
    }
}

// ======= Hiển thị =======
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawPolygons();
    glFlush();
}

// ======= Khởi tạo =======
void init() {
    glClearColor(1, 1, 1, 1); // nền trắng
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, winW, 0, winH);
}

// ======= MAIN =======
int main(int argc, char** argv) {
    readPolygons("polygon.txt"); 

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("To mau theo duong bien - Khong de quy ");

    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMainLoop();
    return 0;
}
