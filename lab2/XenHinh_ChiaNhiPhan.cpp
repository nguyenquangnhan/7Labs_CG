#include <GL/glut.h>
#include <vector>
#include <fstream>
#include <iostream>
#include <cmath>
using namespace std;

// ===================== CẤU TRÚC DỮ LIỆU =====================
struct Point { int x, y; };
struct Segment {
    double x0, y0, x1, y1;
    bool clipped;
    double cx0, cy0, cx1, cy1;
};

int W = 800, H = 600;
vector<Point> clipWindow;
vector<Segment> segs;
bool waitingFirst = false;
double px, py;

// ===================== MÃ VÙNG (Ma) =====================
int Ma(Point P) {
    int code = 0;
    int xmin = clipWindow[0].x;
    int ymin = clipWindow[0].y;
    int xmax = clipWindow[1].x;
    int ymax = clipWindow[2].y;

    if (P.x < xmin) code |= 1;  // Trái
    if (P.x > xmax) code |= 2;  // Phải
    if (P.y < ymin) code |= 4;  // Dưới
    if (P.y > ymax) code |= 8;  // Trên
    return code;
}

// ===================== HÀM XÉN NHỊ PHÂN (Theo GIÁO TRÌNH) =====================
void BinaryClip(Point A, Point B) {
    int maA = Ma(A);
    int maB = Ma(B);

    // TH1: Cả hai trong
    if ((maA | maB) == 0) {
        Segment s;
        s.x0 = A.x; s.y0 = A.y;
        s.x1 = B.x; s.y1 = B.y;
        s.clipped = true;
        s.cx0 = s.x0; s.cy0 = s.y0; s.cx1 = s.x1; s.cy1 = s.y1;
        segs.push_back(s);
        return;
    }

    // TH2: Cả hai ngoài cùng phía
    if ((maA & maB) != 0) return;

    // TH3: Một trong - một ngoài
    if ((maA == 0 && maB != 0) || (maA != 0 && maB == 0)) {
        if (maA != 0 && maB == 0) swap(A, B); // Đảm bảo A trong, B ngoài

        Point P = A, Q = B, M;
        // Lặp cho đến khi hai điểm rất gần nhau
        while (abs(P.x - Q.x) + abs(P.y - Q.y) > 2) {
            M.x = (P.x + Q.x) / 2;
            M.y = (P.y + Q.y) / 2;
            if (Ma(M) == 0)
                P = M;
            else
                Q = M;
        }
        Segment s;
        s.x0 = A.x; s.y0 = A.y;
        s.x1 = P.x; s.y1 = P.y;
        s.clipped = true;
        s.cx0 = s.x0; s.cy0 = s.y0;
        s.cx1 = s.x1; s.cy1 = s.y1;
        segs.push_back(s);
        return;
    }

    // TH4: Cả hai ngoài nhưng không cùng phía
    if ((maA != 0 && maB != 0) && ((maA & maB) == 0)) {
        Point P = A, Q = B, M;
        M.x = (P.x + Q.x) / 2;
        M.y = (P.y + Q.y) / 2;

        while ((Ma(M) != 0) && (abs(P.x - Q.x) + abs(P.y - Q.y) > 2)) {
            if ((Ma(P) & Ma(M)) != 0)
                P = M;
            else
                Q = M;
            M.x = (P.x + Q.x) / 2;
            M.y = (P.y + Q.y) / 2;
        }

        if (Ma(M) == 0) {
            BinaryClip(P, M);
            BinaryClip(M, Q);
        }
    }
}

// ===================== VẼ =====================
void drawLine(double x0, double y0, double x1, double y1) {
    glBegin(GL_LINES);
    glVertex2d(x0, y0);
    glVertex2d(x1, y1);
    glEnd();
}

void drawClipWindow() {
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    for (auto &p : clipWindow) glVertex2i(p.x, p.y);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawClipWindow();

    for (auto &s : segs) {
        if (!s.clipped) {
            glColor3f(0, 0.6f, 0);  // đoạn gốc
            drawLine(s.x0, s.y0, s.x1, s.y1);
        } else {
            glColor3f(1, 0, 0);     // đoạn đã xén
            drawLine(s.cx0, s.cy0, s.cx1, s.cy1);
        }
    }
    glFlush();
}

// ===================== CHUỘT =====================
void mouse(int button, int state, int x, int y) {
    if (state != GLUT_DOWN) return;
    double mx = x;
    double my = H - y;

    if (button == GLUT_LEFT_BUTTON) {
        if (!waitingFirst) {
            px = mx; py = my;
            waitingFirst = true;
        } else {
            Segment orig;
            orig.x0 = px; orig.y0 = py;
            orig.x1 = mx; orig.y1 = my;
            orig.clipped = false;
            segs.push_back(orig);

            Point A = {(int)px, (int)py};
            Point B = {(int)mx, (int)my};
            BinaryClip(A, B);

            waitingFirst = false;
            glutPostRedisplay();
        }
    } else if (button == GLUT_RIGHT_BUTTON) {
        segs.clear();
        waitingFirst = false;
        glutPostRedisplay();
    }
}

// ===================== ĐỌC FILE =====================
void readClipWindow(const char* filename) {
    ifstream in(filename);
    if (!in) {
        cerr << "Không thể mở file dữ liệu!" << endl;
        exit(1);
    }
    int n; in >> n;
    clipWindow.resize(n);
    for (int i = 0; i < n; i++)
        in >> clipWindow[i].x >> clipWindow[i].y;
    in.close();
}

// ===================== MAIN =====================
void initGL() {
    glClearColor(1, 1, 1, 1);
    gluOrtho2D(0, W, 0, H);
}

int main(int argc, char** argv) {
    readClipWindow("clip.txt");

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(W, H);
    glutCreateWindow("Binary Line Clipping ");
    initGL();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMainLoop();
    return 0;
}
