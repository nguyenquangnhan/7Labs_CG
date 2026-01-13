#include <GL/glut.h>
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

const int GRID_U = 50;
const int GRID_V = 50;

int shape_mode = 1; // 1:Sphere, 2:Ellipsoid, 3:Toroid, 4:Hyperboloid
float rotX = -30.0f, rotY = 30.0f;

// 1. VẼ MẶT CẦU (Sphere)
void drawSphere(float r) {
    float u, v, du = 2 * M_PI / GRID_U, dv = M_PI / GRID_V;
    glColor3f(0.0f, 1.0f, 0.0f); // Xanh lá
    for (v = -M_PI / 2; v <= M_PI / 2; v += dv) {
        glBegin(GL_LINE_STRIP);
        for (u = 0; u <= 2 * M_PI; u += du) {
            float x = r * cos(u) * cos(v);
            float y = r * sin(u) * cos(v);
            float z = r * sin(v);
            glVertex3f(x, z, y);
        }
        glEnd();
    }
    for (u = 0; u <= 2 * M_PI; u += du) {
        glBegin(GL_LINE_STRIP);
        for (v = -M_PI / 2; v <= M_PI / 2; v += dv) {
            float x = r * cos(u) * cos(v);
            float y = r * sin(u) * cos(v);
            float z = r * sin(v);
            glVertex3f(x, z, y);
        }
        glEnd();
    }
}

// 2. VẼ ELLIPSOID
void drawEllipsoid(float rx, float ry, float rz) {
    float u, v, du = 2 * M_PI / GRID_U, dv = M_PI / GRID_V;
    glColor3f(1.0f, 1.0f, 0.0f); // Vàng
    for (v = -M_PI / 2; v <= M_PI / 2; v += dv) {
        glBegin(GL_LINE_STRIP);
        for (u = 0; u <= 2 * M_PI; u += du) {
            float x = rx * cos(u) * cos(v);
            float y = ry * sin(u) * cos(v);
            float z = rz * sin(v);
            glVertex3f(x, z, y);
        }
        glEnd();
    }
    for (u = 0; u <= 2 * M_PI; u += du) {
        glBegin(GL_LINE_STRIP);
        for (v = -M_PI / 2; v <= M_PI / 2; v += dv) {
            float x = rx * cos(u) * cos(v);
            float y = ry * sin(u) * cos(v);
            float z = rz * sin(v);
            glVertex3f(x, z, y);
        }
        glEnd();
    }
}

// 3. VẼ MẶT XUYẾN (Toroid)
void drawToroid(float R, float a) {
    float u, v, du = 2 * M_PI / GRID_U, dv = 2 * M_PI / GRID_V;
    glColor3f(1.0f, 0.0f, 1.0f); // Tím
    for (u = 0; u < 2 * M_PI; u += du) {
        glBegin(GL_LINE_STRIP);
        for (v = 0; v <= 2 * M_PI; v += dv) {
            float x = (R + a * cos(v)) * cos(u);
            float y = (R + a * cos(v)) * sin(u);
            float z = a * sin(v);
            glVertex3f(x, z, y);
        }
        glEnd();
    }
    for (v = 0; v <= 2 * M_PI; v += dv) {
        glBegin(GL_LINE_STRIP);
        for (u = 0; u <= 2 * M_PI; u += du) {
            float x = (R + a * cos(v)) * cos(u);
            float y = (R + a * cos(v)) * sin(u);
            float z = a * sin(v);
            glVertex3f(x, z, y);
        }
        glEnd();
    }
}

// 4. VẼ HYPERBOLOID
void drawHyperboloid() {
    float u, v, du = 0.1, dv = 0.1;
    float range = 2.0;
    glColor3f(0.5f, 0.5f, 1.0f); // Xanh nhạt
    for (u = -range; u <= range; u += du) {
        glBegin(GL_LINE_STRIP);
        for (v = -range; v <= range; v += dv) {
            float x = u;
            float y = v;
            float z = x*x - y*y;
            glVertex3f(x, z, y);
        }
        glEnd();
    }
    for (v = -range; v <= range; v += dv) {
        glBegin(GL_LINE_STRIP);
        for (u = -range; u <= range; u += du) {
            float x = u;
            float y = v;
            float z = x*x - y*y;
            glVertex3f(x, z, y);
        }
        glEnd();
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(5.0, 5.0, 5.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    glRotatef(rotX, 1.0, 0.0, 0.0);
    glRotatef(rotY, 0.0, 1.0, 0.0);

    // Vẽ trục
    glBegin(GL_LINES);
    glColor3f(1, 0, 0); glVertex3f(0, 0, 0); glVertex3f(3, 0, 0);
    glColor3f(0, 1, 0); glVertex3f(0, 0, 0); glVertex3f(0, 3, 0);
    glColor3f(0, 0, 1); glVertex3f(0, 0, 0); glVertex3f(0, 0, 3);
    glEnd();

    switch (shape_mode) {
        case 1: drawSphere(2.0); break;
        case 2: drawEllipsoid(1.5, 2.5, 1.0); break;
        case 3: drawToroid(2.0, 0.5); break;
        case 4: drawHyperboloid(); break;
    }
    glFlush();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w / h, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y) {
    if (key >= '1' && key <= '4') {
        shape_mode = key - '0';
        printf("Chuyen sang hinh so: %d\n", shape_mode);
        glutPostRedisplay();
    } else if (key == 27) exit(0);
}

void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP: rotX -= 5.0f; break;
        case GLUT_KEY_DOWN: rotX += 5.0f; break;
        case GLUT_KEY_LEFT: rotY -= 5.0f; break;
        case GLUT_KEY_RIGHT: rotY += 5.0f; break;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Lab 5.2: Mat tron xoay");
    glEnable(GL_DEPTH_TEST);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);

    printf("--- LAB 5.2 ---\n");
    printf("Phim 1: Mat Cau (Sphere)\n");
    printf("Phim 2: Ellipsoid\n");
    printf("Phim 3: Mat Xuyen (Toroid)\n");
    printf("Phim 4: Hyperboloid\n");
    printf("Phim Mui ten: Xoay camera\n");

    glutMainLoop();
    return 0;
}