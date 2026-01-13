#include <GL/glut.h>
#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

const int GRID_U = 50;
const int GRID_V = 50;

int shape_mode = 1; // 1: Cylinder, 2: Cone
float rotX = -30.0f, rotY = 30.0f;

// 1. VẼ MẶT TRỤ TRÒN (Cylinder)
void drawCylinder(float r, float h) {
    float u, v, du = 2 * M_PI / GRID_U, dv = 1.0 / GRID_V;
    glColor3f(0.0f, 1.0f, 1.0f); // Màu Cyan
    for (u = 0; u < 2 * M_PI; u += du) {
        glBegin(GL_LINE_STRIP);
        for (v = 0; v <= 1.0; v += dv) {
            float x = r * cos(u);
            float y = r * sin(u);
            float z = h * v - h/2;
            glVertex3f(x, z, y);
        }
        glEnd();
    }
    // Vẽ vòng ngang
    for (v = 0; v <= 1.0; v += dv) {
        glBegin(GL_LINE_LOOP);
        for (u = 0; u < 2 * M_PI; u += du) {
            float x = r * cos(u);
            float y = r * sin(u);
            float z = h * v - h/2;
            glVertex3f(x, z, y);
        }
        glEnd();
    }
}

// 2. VẼ MẶT NÓN (Cone)
void drawCone(float r, float h) {
    float u, v, du = 2 * M_PI / GRID_U, dv = 1.0 / GRID_V;
    glColor3f(1.0f, 0.5f, 0.0f); // Màu Cam
    for (u = 0; u < 2 * M_PI; u += du) {
        glBegin(GL_LINE_STRIP);
        for (v = 0; v <= 1.0; v += dv) {
            float x = v * r * cos(u);
            float y = v * r * sin(u);
            float z = v * h;
            glVertex3f(x, z - h/2, y);
        }
        glEnd();
    }
    for (v = 0; v <= 1.0; v += dv) {
        glBegin(GL_LINE_LOOP);
        for (u = 0; u < 2 * M_PI; u += du) {
            float x = v * r * cos(u);
            float y = v * r * sin(u);
            float z = v * h;
            glVertex3f(x, z - h/2, y);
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

    // Vẽ trục tọa độ
    glBegin(GL_LINES);
    glColor3f(1, 0, 0); glVertex3f(0, 0, 0); glVertex3f(3, 0, 0); // X
    glColor3f(0, 1, 0); glVertex3f(0, 0, 0); glVertex3f(0, 3, 0); // Y
    glColor3f(0, 0, 1); glVertex3f(0, 0, 0); glVertex3f(0, 0, 3); // Z
    glEnd();

    switch (shape_mode) {
        case 1: drawCylinder(1.5, 3.0); break;
        case 2: drawCone(1.5, 3.0); break;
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
    if (key >= '1' && key <= '2') {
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
    glutCreateWindow("Lab 5.1: Mat co quy tac");
    glEnable(GL_DEPTH_TEST);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);

    printf("--- LAB 5.1 ---\n");
    printf("Phim 1: Mat Tru Tron (Cylinder)\n");
    printf("Phim 2: Mat Non (Cone)\n");
    printf("Phim Mui ten: Xoay camera\n");

    glutMainLoop();
    return 0;
}