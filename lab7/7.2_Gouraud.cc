#include <GL/glut.h>
#include <math.h>
#include <iostream>

// --- Cấu trúc dữ liệu ---
struct Point { float x, y, z, i; };

// Dữ liệu đề bài: A, B, C, D
Point A = {0.0f, 0.0f, 0.0f, 8.0f};
Point B = {4.0f, 0.0f, 0.0f, 2.0f};
Point C = {4.0f, 8.0f, 0.0f, 6.0f};
Point D = {0.0f, 8.0f, 0.0f, 4.0f};

// Camera
float theta = 0.0f;
float phi = 0.0f;
float radius = 15.0f;
const float DEG2RAD = 3.14159f / 180.0f;

// Hàm này áp dụng công thức nội suy tuyến tính (Bilinear Interpolation)
float calculateIntensity(float x, float y) {
    // 1. Tìm tỉ lệ vị trí của y trên trục dọc (từ 0 đến 1)
    float factorY = (y - A.y) / (D.y - A.y);
    
    // 2. Nội suy cường độ trên hai cạnh dọc (Trái & Phải)
    // Cạnh trái AD:
    float I_left = A.i + (D.i - A.i) * factorY;
    // Cạnh phải BC:
    float I_right = B.i + (C.i - B.i) * factorY;

    // 3. Tìm tỉ lệ vị trí của x trên trục ngang (từ 0 đến 1)
    float factorX = (x - A.x) / (B.x - A.x);
    
    // 4. Nội suy cường độ tại điểm (x,y) nằm giữa cạnh trái và phải
    float I_final = I_left + (I_right - I_left) * factorX;
    
    return I_final;
}

void init() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH); 
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Tính toán Camera
    float camX = radius * sin(theta * DEG2RAD) * cos(phi * DEG2RAD);
    float camY = radius * sin(phi * DEG2RAD);
    float camZ = radius * cos(theta * DEG2RAD) * cos(phi * DEG2RAD);
    
    gluLookAt(camX + 2.0, camY + 4.0, camZ, 
              2.0, 4.0, 0.0, 
              0.0, 1.0, 0.0);

    // Vẽ trục tọa độ
    glBegin(GL_LINES);
        glColor3f(1, 0, 0); glVertex3f(0, 0, 0); glVertex3f(10, 0, 0); // X
        glColor3f(0, 1, 0); glVertex3f(0, 0, 0); glVertex3f(0, 10, 0); // Y
        glColor3f(0, 0, 1); glVertex3f(0, 0, 0); glVertex3f(0, 0, 10); // Z
    glEnd();

    // --- VẼ BỀ MẶT MỊN BẰNG CÁCH CHIA NHỎ LƯỚI (TESSELLATION) ---
    // Thay vì vẽ điểm, ta vẽ các hình vuông nhỏ ghép lại
    float step = 0.1f; // Độ mịn của lưới (càng nhỏ càng mịn)

    glBegin(GL_QUADS);
    // Quét hết bề mặt hình chữ nhật
    for (float y = 0.0f; y < 8.0f; y += step) {
        for (float x = 0.0f; x < 4.0f; x += step) {
            
            // Ta cần tính màu cho 4 góc của ô vuông nhỏ này:
            // P1(x, y)       P4(x+step, y)
            // P2(x, y+step)  P3(x+step, y+step)
            
            // Góc dưới trái
            float i1 = calculateIntensity(x, y) / 10.0f;
            glColor3f(i1, i1, i1);
            glVertex3f(x, y, 0.0f);

            // Góc dưới phải
            float i2 = calculateIntensity(x + step, y) / 10.0f;
            glColor3f(i2, i2, i2);
            glVertex3f(x + step, y, 0.0f);

            // Góc trên phải
            float i3 = calculateIntensity(x + step, y + step) / 10.0f;
            glColor3f(i3, i3, i3);
            glVertex3f(x + step, y + step, 0.0f);

            // Góc trên trái
            float i4 = calculateIntensity(x, y + step) / 10.0f;
            glColor3f(i4, i4, i4);
            glVertex3f(x, y + step, 0.0f);
        }
    }
    glEnd();

    glutSwapBuffers();
}

// --- Các hàm sự kiện (Giữ nguyên) ---
void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_LEFT: theta -= 5.0f; break;
        case GLUT_KEY_RIGHT: theta += 5.0f; break;
        case GLUT_KEY_UP: phi += 5.0f; break;
        case GLUT_KEY_DOWN: phi -= 5.0f; break;
    }
    // Giới hạn góc nhìn để không bị lật ngược
    if (phi > 89.0f) phi = 89.0f;
    if (phi < -89.0f) phi = -89.0f;
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        radius -= 1.0f;
        if (radius < 2.0f) radius = 2.0f;
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        radius += 1.0f;
    }
    glutPostRedisplay();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w / (float)h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Gouraud ");
    
    init();
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);
    
    std::cout << "Su dung phim Mui ten de xoay. Chuot de Zoom." << std::endl;
    
    glutMainLoop();
    return 0;
}