    #include <GL/glut.h>
#include <math.h>
#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

// --- CẤU TRÚC DỮ LIỆU ---
struct Point3D {
    float x, y, z;
};

struct Face {
    int v1, v2, v3; // Lưu chỉ số (index) của 3 đỉnh trong mảng vertices
};

// --- BIẾN TOÀN CỤC ---
vector<Point3D> vertices; // Danh sách các đỉnh đọc từ file
vector<Face> faces;       // Danh sách các mặt đọc từ file

float theta = 0.5f, phi = 0.5f, radius = 5.0f;
float eyeX, eyeY, eyeZ;

// --- ĐỌC FILE ---
void loadObject(const char* filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Khong the mo file " << filename << "!" << endl;
        exit(1);
    }

    int numVertices;
    file >> numVertices;
    vertices.resize(numVertices);
    for (int i = 0; i < numVertices; i++) {
        file >> vertices[i].x >> vertices[i].y >> vertices[i].z;
    }

    int numFaces;
    file >> numFaces;
    faces.resize(numFaces);
    for (int i = 0; i < numFaces; i++) {
        file >> faces[i].v1 >> faces[i].v2 >> faces[i].v3;
    }
    file.close();
    cout << "Da doc file thanh cong: " << numVertices << " dinh, " << numFaces << " mat." << endl;
}

// --- CÁC HÀM TOÁN HỌC ---
Point3D vectorSub(Point3D p1, Point3D p2) {
    Point3D v;
    v.x = p2.x - p1.x; v.y = p2.y - p1.y; v.z = p2.z - p1.z;
    return v;
}

Point3D crossProduct(Point3D u, Point3D v) {
    Point3D n;
    n.x = u.y * v.z - u.z * v.y;
    n.y = u.z * v.x - u.x * v.z;
    n.z = u.x * v.y - u.y * v.x;
    return n;
}
float dotProduct(Point3D u, Point3D v) {
    return u.x * v.x + u.y * v.y + u.z * v.z;
}

float calculateVisibility(Face f) {
    Point3D p1 = vertices[f.v1];
    Point3D p2 = vertices[f.v2];
    Point3D p3 = vertices[f.v3];

    // 1. Tính vector pháp tuyến
    Point3D u = vectorSub(p1, p2);
    Point3D v = vectorSub(p1, p3);
    Point3D normal = crossProduct(u, v);

    // 2. Tính vector nhìn
    Point3D viewVec;
    viewVec.x = eyeX - p1.x;
    viewVec.y = eyeY - p1.y;
    viewVec.z = eyeZ - p1.z;

    // 3. Trả về tích vô hướng
    return dotProduct(normal, viewVec);
}

// Hàm vẽ một mặt (chỉ vẽ, không tính toán logic)
void drawSingleFace(Face f) {
    glBegin(GL_LINE_LOOP);
    glVertex3f(vertices[f.v1].x, vertices[f.v1].y, vertices[f.v1].z);
    glVertex3f(vertices[f.v2].x, vertices[f.v2].y, vertices[f.v2].z);
    glVertex3f(vertices[f.v3].x, vertices[f.v3].y, vertices[f.v3].z);
    glEnd();
}

// --- HÀM HIỂN THỊ CHÍNH ---
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Cập nhật camera
    eyeX = radius * cos(phi) * sin(theta);
    eyeY = radius * sin(phi);
    eyeZ = radius * cos(phi) * cos(theta);
    gluLookAt(eyeX, eyeY, eyeZ, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    // Vẽ trục tọa độ
    glDisable(GL_LINE_STIPPLE);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glColor3f(1, 0, 0); glVertex3f(-10, 0, 0); glVertex3f(10, 0, 0);
    glColor3f(0, 1, 0); glVertex3f(0, -10, 0); glVertex3f(0, 10, 0);
    glColor3f(0, 0, 1); glVertex3f(0, 0, -10); glVertex3f(0, 0, 10);
    glEnd();

    // --- PASS 1: VẼ MẶT KHUẤT (BACK-FACE) TRƯỚC ---
    // Điều kiện: Dot Product <= 0 --> Vẽ nét đứt
    glEnable(GL_LINE_STIPPLE);
    glLineStipple(1, 0x00FF);   // Nét đứt thưa
    glLineWidth(1.0f);
    glColor3f(0.7f, 0.7f, 0.7f); // Màu xám nhạt

    for (size_t i = 0; i < faces.size(); i++) {
        if (calculateVisibility(faces[i]) <= 0) {
            drawSingleFace(faces[i]);
        }
    }
    glDisable(GL_LINE_STIPPLE); // Tắt nét đứt

    // --- PASS 2: VẼ MẶT NHÌN THẤY (FRONT-FACE) SAU ---
    // Điều kiện: Dot Product > 0 --> Vẽ nét liền
    glLineWidth(2.5f);           // Nét đậm
    glColor3f(0.0f, 0.0f, 0.0f); // Màu đen

    for (size_t i = 0; i < faces.size(); i++) {
        if (calculateVisibility(faces[i]) > 0) {
            drawSingleFace(faces[i]);
        }
    }

    glutSwapBuffers();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float aspect = (float)w / (float)h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, aspect, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void specialKeys(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_LEFT: theta -= 0.1f; break;
    case GLUT_KEY_RIGHT: theta += 0.1f; break;
    case GLUT_KEY_UP: if (phi < 1.5f) phi += 0.1f; break;
    case GLUT_KEY_DOWN: if (phi > -1.5f) phi -= 0.1f; break;
    }
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if (state == GLUT_DOWN) {
        if (button == GLUT_LEFT_BUTTON) radius -= 0.5f;
        else if (button == GLUT_RIGHT_BUTTON) radius += 0.5f;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    // Đọc dữ liệu trước khi khởi tạo OpenGL
    loadObject("object.txt");

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("VKU - File Loading & Back-face Stippling");

    glClearColor(1.0, 1.0, 1.0, 1.0);
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);

    glutMainLoop();
    return 0;
}