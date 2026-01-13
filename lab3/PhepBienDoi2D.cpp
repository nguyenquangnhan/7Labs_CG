#define _USE_MATH_DEFINES // De su dung cac hang so toan hoc nhu M_PI
#include <cmath>
#include <GL/glut.h>
#include <string>
#include <iostream>
#include <vector>
#include <cstdio>

// --- Ghi chu: Dinh nghia cac thong so ---
const int WINDOW_WIDTH = 800; // Chieu rong cua so
const int WINDOW_HEIGHT = 600; // Chieu cao cua so
const float SCALE_FACTOR = 1.5; // He so ti le (phong to 1.5 lan)
const float ROTATION_ANGLE = 45.0; // Goc quay (45 do)

// --- Ghi chu: Cau truc luu diem 2D ---
struct Point {
    float x, y; // Mot diem luon co toa do x va y
};

// --- Ghi chu: Bien toan cuc ---
Point triA, triB, triC; // 3 dinh cua tam giac GOC (mau xanh)
Point triA_new, triB_new, triC_new; // 3 dinh cua tam giac BIEN DOI (mau do)
int createClickCount = 0;
enum State {
    STATE_TRANSLATE, STATE_SCALE, STATE_ROTATE, STATE_REFLECT
};
State currentState = STATE_TRANSLATE;
int transformClickCount = 0;
Point p1, p2;
Point center;
float reflect_m, reflect_b;
bool isVerticalLine = false;
float verticalLineX = 0;

// === Ghi chu: Cac ham bien doi toan hoc (Giong bai truoc) ===
Point translate(Point p, float vx, float vy) {
    return { p.x + vx, p.y + vy };
}
Point scale(Point p, Point center, float k) {
    return {
        center.x + k * (p.x - center.x),
        center.y + k * (p.y - center.y)
    };
}
Point rotate(Point p, Point center, float angleDeg) {
    float angleRad = angleDeg * M_PI / 180.0;
    float cosTheta = cos(angleRad);
    float sinTheta = sin(angleRad);
    return {
        center.x + (p.x - center.x) * cosTheta - (p.y - center.y) * sinTheta,
        center.y + (p.x - center.x) * sinTheta + (p.y - center.y) * cosTheta
    };
}
Point reflect(Point p, float m, float b) {
    float A = m, B = -1.0, C = b;
    float D = -2 * (A * p.x + B * p.y + C) / (A * A + B * B);
    return { p.x + A * D, p.y + B * D };
}
Point reflectVertical(Point p, float c) {
    return { 2 * c - p.x, p.y };
}
// === Ket thuc cac ham bien doi ===


// === Ghi chu: Cac ham ve ===

void drawText(float x, float y, const char* text) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }
}

void drawPoint(Point p) {
    glPointSize(5.0);
    glBegin(GL_POINTS);
    glVertex2f(p.x, p.y);
    glEnd();
}

void drawPointWithLabel(Point p, std::string label) {
    drawPoint(p);
    char buffer[50];
    // --- THAY DOI ---
    // Gio toa do se la so am, nen (int) van hoat dong dung
    sprintf(buffer, "%s (%d, %d)", label.c_str(), (int)p.x, (int)p.y);
    drawText(p.x + 5, p.y + 5, buffer);
}

void drawTriangleLines(Point p1, Point p2, Point p3) {
    glBegin(GL_LINE_LOOP);
    glVertex2f(p1.x, p1.y);
    glVertex2f(p2.x, p2.y);
    glVertex2f(p3.x, p3.y);
    glEnd();
}

void drawLine(Point p1, Point p2) {
    glBegin(GL_LINES);
    glVertex2f(p1.x, p1.y);
    glVertex2f(p2.x, p2.y);
    glEnd();
}

// --- Ghi chu: Ham moi - Ve he truc toa do ---
void drawAxes() {
    // --- THAY DOI ---
    // Ve 2 truc X, Y di qua GOC (0,0) moi o giua man hinh
    glColor3f(0.8, 0.8, 0.8); // Mau xam nhat
    glBegin(GL_LINES);
    
    // Truc X (tu -400, 0 den 400, 0)
    glVertex2f(-WINDOW_WIDTH / 2.0f, 0);
    glVertex2f(WINDOW_WIDTH / 2.0f, 0);

    // Truc Y (tu 0, -300 den 0, 300)
    glVertex2f(0, -WINDOW_HEIGHT / 2.0f);
    glVertex2f(0, WINDOW_HEIGHT / 2.0f);
    glEnd();
}


// === Ghi chu: Ham logic thuc hien bien doi ===
void applyTransform() {
    switch (currentState) {
    case STATE_TRANSLATE: {
        float vx = p2.x - p1.x;
        float vy = p2.y - p1.y;
        triA_new = translate(triA, vx, vy);
        triB_new = translate(triB, vx, vy);
        triC_new = translate(triC, vx, vy);
        break;
    }
    case STATE_SCALE:
        triA_new = scale(triA, center, SCALE_FACTOR);
        triB_new = scale(triB, center, SCALE_FACTOR);
        triC_new = scale(triC, center, SCALE_FACTOR);
        break;
    case STATE_ROTATE:
        triA_new = rotate(triA, center, ROTATION_ANGLE);
        triB_new = rotate(triB, center, ROTATION_ANGLE);
        triC_new = rotate(triC, center, ROTATION_ANGLE);
        break;
    case STATE_REFLECT:
        if (isVerticalLine) {
            triA_new = reflectVertical(triA, verticalLineX);
            triB_new = reflectVertical(triB, verticalLineX);
            triC_new = reflectVertical(triC, verticalLineX);
        } else {
            triA_new = reflect(triA, reflect_m, reflect_b);
            triB_new = reflect(triB, reflect_m, reflect_b);
            triC_new = reflect(triC, reflect_m, reflect_b);
        }
        break;
    }
}

// === Ghi chu: Ham xu ly su kien click chuot (Da cap nhat) ===
void mouseClick(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        // --- THAY DOI ---
        // Chuyen doi toa do cua so (x: 0 -> 800, y: 0 -> 600 (tu tren xuong))
        // ve toa do OpenGL (x: -400 -> 400, y: 300 -> -300 (tu tren xuong))
        // x_new = x_mouse - (WIDTH / 2)
        // y_new = (HEIGHT / 2) - y_mouse
        Point clickPos = { (float)x - (WINDOW_WIDTH / 2.0f), (WINDOW_HEIGHT / 2.0f) - (float)y };

        // --- GIAI DOAN 1: Tao tam giac ---
        if (createClickCount < 3) {
            if (createClickCount == 0) {
                triA = clickPos;
            } else if (createClickCount == 1) {
                triB = clickPos;
            } else if (createClickCount == 2) {
                triC = clickPos;
                triA_new = triA;
                triB_new = triB;
                triC_new = triC;
            }
            createClickCount++;
        }
        // --- GIAI DOAN 2: Thuc hien bien doi (khi da co tam giac) ---
        else {
            transformClickCount++;
            switch (currentState) {
            case STATE_TRANSLATE:
                if (transformClickCount == 1) p1 = clickPos;
                else {
                    p2 = clickPos;
                    applyTransform();
                    transformClickCount = 0;
                }
                break;
            case STATE_SCALE:
                center = clickPos;
                applyTransform();
                transformClickCount = 0;
                break;
            case STATE_ROTATE:
                center = clickPos;
                applyTransform();
                transformClickCount = 0;
                break;
            case STATE_REFLECT:
                if (transformClickCount == 1) p1 = clickPos;
                else {
                    p2 = clickPos;
                    if (fabs(p2.x - p1.x) < 0.001) {
                        isVerticalLine = true;
                        verticalLineX = p1.x;
                    } else {
                        isVerticalLine = false;
                        reflect_m = (p2.y - p1.y) / (p2.x - p1.x);
                        reflect_b = p1.y - reflect_m * p1.x;
                    }
                    applyTransform();
                    transformClickCount = 0;
                }
                break;
            }
        }
        glutPostRedisplay();
    }
}

// === Ghi chu: Ham xu ly menu (chuot phai) ===
void processMenu(int option) {
    currentState = (State)option;
    transformClickCount = 0; 
    
    triA_new = triA;
    triB_new = triB;
    triC_new = triC;

    p1 = p2 = center = { -1000, -1000 }; // --- THAY DOI --- Dat xa hon de an di
    reflect_m = 0; reflect_b = 0; isVerticalLine = false;

    glutPostRedisplay();
}

// === Ghi chu: Ham tao menu ===
void createMenu() {
    glutCreateMenu(processMenu);
    glutAddMenuEntry("Phep Tinh Tien", STATE_TRANSLATE);
    glutAddMenuEntry("Phep Ti Le", STATE_SCALE);
    glutAddMenuEntry("Phep Quay", STATE_ROTATE);
    glutAddMenuEntry("Phep Doi Xung", STATE_REFLECT);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

// === Ghi chu: Ham ve chinh (Da cap nhat) ===
void display() {
    glClear(GL_COLOR_BUFFER_BIT); 
    
    // 1. Ve he truc toa do
    drawAxes();

    // 2. Ve cac diem da tao
    if (createClickCount >= 1) {
        glColor3f(0.0, 0.0, 1.0);
        drawPointWithLabel(triA, "A");
    }
    if (createClickCount >= 2) {
        glColor3f(0.0, 0.0, 1.0);
        drawPointWithLabel(triB, "B");
    }

    // 3. Khi da du 3 diem -> Ve tam giac va phep bien doi
    if (createClickCount >= 3) {
        // Ve tam giac goc (xanh)
        glColor3f(0.0, 0.0, 1.0);
        drawTriangleLines(triA, triB, triC);
        drawPointWithLabel(triA, "A");
        drawPointWithLabel(triB, "B");
        drawPointWithLabel(triC, "C");

        // Ve tam giac bien doi (do)
        glColor3f(1.0, 0.0, 0.0);
        drawTriangleLines(triA_new, triB_new, triC_new);
        drawPointWithLabel(triA_new, "A'");
        drawPointWithLabel(triB_new, "B'");
        drawPointWithLabel(triC_new, "C'");
    }

    // 4. Ve huong dan (HUD - Head-Up Display)
    glColor3f(0.0, 0.0, 0.0);
    std::string text = "";

    if (createClickCount < 3) {
        if (createClickCount == 0) text = "Click chuot trai de tao diem A";
        else if (createClickCount == 1) text = "Click chuot trai de tao diem B";
        else if (createClickCount == 2) text = "Click chuot trai de tao diem C";
    } else {
        text = "Click chuot phai de chon mode. ";
        switch (currentState) {
        case STATE_TRANSLATE:
            text += "Mode: TINH TIEN. ";
            if (transformClickCount == 0) text += "Click diem dau vector.";
            else {
                text += "Click diem cuoi vector.";
                drawPoint(p1);
            }
            if (transformClickCount == 0 && p2.x != -1000) drawLine(p1, p2); // --- THAY DOI ---
            break;
        case STATE_SCALE:
            text += "Mode: TI LE (k=1.5). Click chon tam ti le.";
            if(center.x != -1000) drawPoint(center); // --- THAY DOI ---
            break;
        case STATE_ROTATE:
            text += "Mode: QUAY (goc=45). Click chon tam quay.";
            if(center.x != -1000) drawPoint(center); // --- THAY DOI ---
            break;
        case STATE_REFLECT:
            text += "Mode: DOI XUNG. ";
            if (transformClickCount == 0) text += "Click diem 1 tren duong thang.";
            else {
                text += "Click diem 2 tren duong thang.";
                drawPoint(p1);
            }
            // --- THAY DOI --- Ve duong thang doi xung cho he toa do moi
            if (transformClickCount == 0 && (reflect_b != 0 || isVerticalLine)) {
                if (isVerticalLine) {
                    // Ve duong doc tu duoi len tren
                    drawLine({ verticalLineX, -WINDOW_HEIGHT / 2.0f }, { verticalLineX, WINDOW_HEIGHT / 2.0f });
                }
                else {
                    // Ve duong xien tu trai sang phai
                    float y_left = reflect_m * (-WINDOW_WIDTH / 2.0f) + reflect_b;
                    float y_right = reflect_m * (WINDOW_WIDTH / 2.0f) + reflect_b;
                    drawLine({-WINDOW_WIDTH / 2.0f, y_left}, {WINDOW_WIDTH / 2.0f, y_right});
                }
            }
            break;
        }
    }
    
    // --- THAY DOI --- Ve text o goc tren trai cua he toa do moi
    // Vi tri (-400, 300) la goc tren trai, ta dich vao 1 chut
    drawText(-WINDOW_WIDTH / 2.0f + 10, WINDOW_HEIGHT / 2.0f - 20, text.c_str());

    glutSwapBuffers();
}

// --- Ghi chu: Ham khoi tao ---
void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0); // Dat mau nen la mau trang
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    // --- THAY DOI ---
    // Dat he toa do 2D: (0,0) o GOC GIUA MAN HINH
    // (-400, -300) o GOC DUOI BEN TRAI
    // (400, 300) o GOC TREN BEN PHAI
    gluOrtho2D(-WINDOW_WIDTH / 2.0, WINDOW_WIDTH / 2.0, -WINDOW_HEIGHT / 2.0, WINDOW_HEIGHT / 2.0);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // --- THAY DOI --- Dat diem "an" xa hon
    triA = triB = triC = triA_new = triB_new = triC_new = { -1000, -1000 };
    p1 = p2 = center = { -1000, -1000 };
}


int main(int argc, char** argv) {
    glutInit(&argc, argv); 
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB); 
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT); 
    glutInitWindowPosition(100, 100); 
    glutCreateWindow("Lab 3 - Goc (0,0) o Giua"); // --- THAY DOI --- Tieu de

    init(); 
    createMenu(); 
    
    glutDisplayFunc(display); 
    glutMouseFunc(mouseClick); 

    glutMainLoop(); 
    return 0;
}