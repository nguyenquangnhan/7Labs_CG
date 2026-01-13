#include <GL/glut.h>
#include <cmath>
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>

// Định nghĩa PI
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// --- Cấu trúc và hàm toán học cho Vector  ---

struct Point3D { float x, y, z; };
struct Vector3D { float x, y, z; };

Vector3D normalize(Vector3D v) {
    float length = sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (length == 0.0f) return {0, 0, 0};
    return {v.x / length, v.y / length, v.z / length};
}

Vector3D cross_product(Vector3D a, Vector3D b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

float dot_product(Vector3D a, Vector3D b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vector3D subtract(Point3D a, Point3D b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

// --- Dữ liệu (Không đổi) ---
std::vector<Point3D> vertices;
std::vector<std::vector<int>> faces;
float cameraR = 5.0;
float cameraTheta = 45.0;
float cameraPhi = 30.0;

// Hàm tải dữ liệu (Không đổi)
bool loadData(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cerr << "Loi: Khong the mo file " << filename << std::endl;
        return false;
    }
    int numVertices = 0;
    file >> numVertices;
    vertices.resize(numVertices);
    for (int i = 0; i < numVertices; ++i) {
        file >> vertices[i].x >> vertices[i].y >> vertices[i].z;
    }
    int numFaces = 0;
    file >> numFaces;
    faces.resize(numFaces);
    for (int i = 0; i < numFaces; ++i) {
        int numPointsInFace = 0;
        file >> numPointsInFace;
        faces[i].resize(numPointsInFace);
        for (int j = 0; j < numPointsInFace; ++j) {
            file >> faces[i][j];
        }
    }
    file.close();
    std::cout << "Tai du lieu thanh cong: " << numVertices << " dinh, " << numFaces << " mat." << std::endl;
    return true;
}


// --- HÀM "XÉT" MA TRẬN T (Không đổi) ---
// Tự xây dựng ma trận T (View Matrix)
void setupCamera_Manual() {
    // 1. Tính vị trí Mắt (Eye) từ R, Theta, Phi
    float thetaRad = cameraTheta * M_PI / 180.0;
    float phiRad = cameraPhi * M_PI / 180.0;
    
    Point3D eye = {
        cameraR * cos(phiRad) * sin(thetaRad),
        cameraR * sin(phiRad),
        cameraR * cos(phiRad) * cos(thetaRad)
    };
    
    Point3D target = {0.0, 0.0, 0.0};
    Vector3D worldUp = {0.0, 1.0, 0.0};

    // 2. Tính 3 vector cơ sở (u, v, n)
    Vector3D n = normalize(subtract(eye, target));
    Vector3D u = normalize(cross_product(worldUp, n));
    Vector3D v = cross_product(n, u);

    // 3. Xây dựng Ma trận Quan sát T (View Matrix) 4x4
    GLfloat viewMatrix[16];
    viewMatrix[0] = u.x;
    viewMatrix[1] = v.x;
    viewMatrix[2] = n.x;
    viewMatrix[3] = 0.0f;
    viewMatrix[4] = u.y;
    viewMatrix[5] = v.y;
    viewMatrix[6] = n.y;
    viewMatrix[7] = 0.0f;
    viewMatrix[8] = u.z;
    viewMatrix[9] = v.z;
    viewMatrix[10] = n.z;
    viewMatrix[11] = 0.0f;
    viewMatrix[12] = -dot_product(u, {eye.x, eye.y, eye.z});
    viewMatrix[13] = -dot_product(v, {eye.x, eye.y, eye.z});
    viewMatrix[14] = -dot_product(n, {eye.x, eye.y, eye.z});
    viewMatrix[15] = 1.0f;

    // 4. "XÉT" ma trận T
    glLoadMatrixf(viewMatrix);
}

// Hàm vẽ đối tượng (Không đổi)
void drawObject() {
    glColor3f(1.0, 1.0, 1.0);
    for (size_t i = 0; i < faces.size(); ++i) {
        glBegin(GL_LINE_LOOP);
        for (size_t j = 0; j < faces[i].size(); ++j) {
            int vertexIndex = faces[i][j] - 1;
            if (vertexIndex >= 0 && vertexIndex < vertices.size()) {
                glVertex3f(vertices[vertexIndex].x,
                           vertices[vertexIndex].y,
                           vertices[vertexIndex].z);
            }
        }
        glEnd();
    }
}

// Hàm hiển thị (Không đổi)
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity(); 

    // Gọi hàm "xét" ma trận T
    setupCamera_Manual();

    // Vẽ vật thể và trục
    drawObject();
    glBegin(GL_LINES);
    glColor3f(1.0, 0.0, 0.0); glVertex3f(0,0,0); glVertex3f(2,0,0); // X
    glColor3f(0.0, 1.0, 0.0); glVertex3f(0,0,0); glVertex3f(0,2,0); // Y
    glColor3f(0.0, 0.0, 1.0); glVertex3f(0,0,0); glVertex3f(0,0,2); // Z
    glEnd();

    glutSwapBuffers();
}

// Hàm reshape (Không đổi)
// Thực hiện "Phép chiếu Phối cảnh" như trong đề
void reshape(int w, int h) {
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (GLfloat)w / (GLfloat)h, 1.0, 20.0);
    glMatrixMode(GL_MODELVIEW);
}

// --- HÀM XỬ LÝ SỰ KIỆN (Đã cập nhật) ---

// 1. Hàm xử lý phím mũi tên (theo đề)
void specialKeyboard(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP:    // Tăng/giảm Phi (quan sát trên/dưới)
            cameraPhi += 5.0;
            break;
        case GLUT_KEY_DOWN:
            cameraPhi -= 5.0;
            break;
        case GLUT_KEY_LEFT:  // Tăng/giảm Theta (quan sát trái/phải)
            cameraTheta -= 5.0;
            break;
        case GLUT_KEY_RIGHT:
            cameraTheta += 5.0;
            break;
    }
    glutPostRedisplay(); // Yêu cầu vẽ lại
}

// 2. Hàm xử lý click chuột (theo đề)
void mouse(int button, int state, int x, int y) {
    // Chỉ xử lý khi nhấn chuột xuống
    if (state == GLUT_DOWN) {
        switch (button) {
            case GLUT_LEFT_BUTTON:  // Tăng/giảm R (quan sát xa/gần)
                cameraR += 0.5; // Zoom out
                break;
            case GLUT_RIGHT_BUTTON:
                cameraR -= 0.5; // Zoom in
                if (cameraR < 1.0) cameraR = 1.0; // Không cho zoom quá gần
                break;
        }
        glutPostRedisplay(); // Yêu cầu vẽ lại
    }
}

// 3. Hàm xử lý phím thường (chỉ để thoát)
void keyboard(unsigned char key, int x, int y) {
    if (key == 27) { // Phím ESC
        exit(0);
    }
}

// --- HÀM MAIN (Cập nhật đăng ký callback) ---
int main(int argc, char** argv) {
    if (!loadData("data.txt")) {
        return -1;
    }

    // Hướng dẫn điều khiển mới
    std::cout << "--- DIEU KHIEN THEO DE BAI ---" << std::endl;
    std::cout << "PHIM MUI TEN (Trai/Phai): Quay (Theta)" << std::endl;
    std::cout << "PHIM MUI TEN (Len/Xuong): Nang/Ha (Phi)" << std::endl;
    std::cout << "CHUOT TRAI: Zoom Xa (Tang R)" << std::endl;
    std::cout << "CHUOT PHAI: Zoom Gan (Giam R)" << std::endl;
    std::cout << "ESC: Thoat" << std::endl;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("De bai: Ma tran T - Phim mui ten va Chuot");

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1, 0.1, 0.1, 1.0);

    // Đăng ký các hàm callback mới
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);     // Đăng ký hàm phím thường (ESC)
    glutSpecialFunc(specialKeyboard); // Đăng ký hàm phím đặc biệt (mũi tên)
    glutMouseFunc(mouse);           // Đăng ký hàm chuột

    glutMainLoop();
    return 0;
}