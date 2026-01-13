#include <GL/glut.h>
#include <vector>
#include <fstream>
#include <iostream>
using namespace std;

// ======= Cấu trúc dữ liệu =======
struct Point { double x, y; };
struct Segment {
    double x0, y0, x1, y1;
    bool clipped;
    double cx0, cy0, cx1, cy1;
};

// ======= Toàn cục =======
static int W = 800, H = 600;
vector<Point> clipWindow;
vector<Segment> segs;
bool waitingFirst = false;
double px, py;

// ======= Region Codes =======
enum { INSIDE=0, LEFT=1, RIGHT=2, BOTTOM=4, TOP=8 };

// ======= Tạo code vùng =======
int regionCode(double x, double y) {
    double Xmin = clipWindow[0].x, Xmax = clipWindow[1].x;
    double Ymin = clipWindow[0].y, Ymax = clipWindow[2].y;

    int code = INSIDE;
    if (x < Xmin) code |= LEFT;
    else if (x > Xmax) code |= RIGHT;
    if (y < Ymin) code |= BOTTOM;
    else if (y > Ymax) code |= TOP;
    return code;
}

// ======= Thuật toán Cohen–Sutherland =======
bool CohenSutherlandClip(double& x0, double& y0, double& x1, double& y1) {
    double Xmin = clipWindow[0].x, Xmax = clipWindow[1].x;
    double Ymin = clipWindow[0].y, Ymax = clipWindow[2].y;

    int c0 = regionCode(x0, y0);
    int c1 = regionCode(x1, y1);

    while (true) {
        if ((c0 | c1) == 0) return true;      // cả hai trong vùng
        if (c0 & c1) return false;            // cùng nằm ngoài
        int out = c0 ? c0 : c1;
        double x, y;

        if (out & TOP) {
            x = x0 + (x1 - x0) * (Ymax - y0) / (y1 - y0);
            y = Ymax;
        } else if (out & BOTTOM) {
            x = x0 + (x1 - x0) * (Ymin - y0) / (y1 - y0);
            y = Ymin;
        } else if (out & RIGHT) {
            y = y0 + (y1 - y0) * (Xmax - x0) / (x1 - x0);
            x = Xmax;
        } else {
            y = y0 + (y1 - y0) * (Xmin - x0) / (x1 - x0);
            x = Xmin;
        }

        if (out == c0) { x0 = x; y0 = y; c0 = regionCode(x0, y0); }
        else            { x1 = x; y1 = y; c1 = regionCode(x1, y1); }
    }
}

// ======= Đọc vùng xén từ file =======
void readClipWindow(const char* filename) {
    ifstream in(filename);
    if (!in) {
        cerr << "Khong the mo file " << filename << endl;
        exit(1);
    }
    int n;
    in >> n;
    clipWindow.resize(n);
    for (int i = 0; i < n; i++) in >> clipWindow[i].x >> clipWindow[i].y;
    in.close();
    cout << "Da doc " << n << " diem cua vung xen tu file.\n";
}

// ======= Vẽ hình =======
void drawClipWindow() {
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    for (auto &p : clipWindow)
        glVertex2d(p.x, p.y);
    glEnd();
}

void drawLine(double x0, double y0, double x1, double y1) {
    glBegin(GL_LINES);
    glVertex2d(x0, y0);
    glVertex2d(x1, y1);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawClipWindow();
    for (auto &s : segs) {
        glColor3f(0, 1, 0);
        drawLine(s.x0, s.y0, s.x1, s.y1);
        if (s.clipped) {
            glColor3f(1, 0, 0);
            drawLine(s.cx0, s.cy0, s.cx1, s.cy1);
        }
    }
    glFlush();
}

// ======= Xử lý chuột =======
void mouse(int button, int state, int x, int y) {
    if (state != GLUT_DOWN) return;
    double mx = x, my = H - y;

    if (button == GLUT_LEFT_BUTTON) {
        if (!waitingFirst) {
            px = mx; py = my;
            waitingFirst = true;
        } else {
            Segment s; s.x0 = px; s.y0 = py; s.x1 = mx; s.y1 = my;
            double a = s.x0, b = s.y0, c = s.x1, d = s.y1;
            s.clipped = CohenSutherlandClip(a, b, c, d);
            s.cx0 = a; s.cy0 = b; s.cx1 = c; s.cy1 = d;
            segs.push_back(s);
            waitingFirst = false;
            glutPostRedisplay();
        }
    } else if (button == GLUT_RIGHT_BUTTON) {
        segs.clear();
        waitingFirst = false;
        glutPostRedisplay();
    }
}

// ======= Khởi tạo =======
void init() {
    glClearColor(1, 1, 1, 1);
    gluOrtho2D(0, W, 0, H);
}

// ======= MAIN =======
int main(int argc, char** argv) {
    readClipWindow("clip.txt");

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(W, H);
    glutCreateWindow("Xen hinh - Cohen Sutherland ");

    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMainLoop();
    return 0;
}
