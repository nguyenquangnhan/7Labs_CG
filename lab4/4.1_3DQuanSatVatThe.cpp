#include <GL/glut.h>
#include <math.h>
#include <iostream>

// Định nghĩa cấu trúc điểm 3D
struct Point3D {
    float x, y, z;
};

// Mảng chứa 8 đỉnh của hình lập phương (trước khi biến đổi)
Point3D cubeVertices[8] = {
    {-0.5f, -0.5f,  0.5f}, // 0: Trái dưới trước
    { 0.5f, -0.5f,  0.5f}, // 1: Phải dưới trước
    { 0.5f,  0.5f,  0.5f}, // 2: Phải trên trước
    {-0.5f,  0.5f,  0.5f}, // 3: Trái trên trước
    {-0.5f, -0.5f, -0.5f}, // 4: Trái dưới sau
    { 0.5f, -0.5f, -0.5f}, // 5: Phải dưới sau
    { 0.5f,  0.5f, -0.5f}, // 6: Phải trên sau
    {-0.5f,  0.5f, -0.5f}  // 7: Trái trên sau
};

// Các biến góc quay (tính bằng radian để dùng cho hàm sin/cos)
float thetaX = 0.0f;
float thetaY = 0.0f;
float thetaZ = 0.0f;

// --- CÁC HÀM BIẾN ĐỔI THỦ CÔNG (Dựa trên CG.4 Page 11, 12) ---

// 1. Phép quay quanh trục X
Point3D rotateX(Point3D p, float angle) {
    Point3D newP;
    newP.x = p.x;
    newP.y = p.y * cos(angle) - p.z * sin(angle);
    newP.z = p.y * sin(angle) + p.z * cos(angle);
    return newP;
}

// 2. Phép quay quanh trục Y
Point3D rotateY(Point3D p, float angle) {
    Point3D newP;
    newP.y = p.y;
    newP.x = p.z * sin(angle) + p.x * cos(angle);
    newP.z = p.z * cos(angle) - p.x * sin(angle);
    return newP;
}

// 3. Phép quay quanh trục Z
Point3D rotateZ(Point3D p, float angle) {
    Point3D newP;
    newP.z = p.z;
    newP.x = p.x * cos(angle) - p.y * sin(angle);
    newP.y = p.x * sin(angle) + p.y * cos(angle);
    return newP;
}

// Hàm vẽ các mặt của hình lập phương nối các đỉnh đã biến đổi
void drawCube(Point3D v[]) {
    glBegin(GL_QUADS);
    
    // Mặt trước (đỉnh 0, 1, 2, 3) - Màu Đỏ
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(v[0].x, v[0].y, v[0].z);
    glVertex3f(v[1].x, v[1].y, v[1].z);
    glVertex3f(v[2].x, v[2].y, v[2].z);
    glVertex3f(v[3].x, v[3].y, v[3].z);

    // Mặt sau (đỉnh 5, 4, 7, 6) - Màu Xanh lá
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(v[5].x, v[5].y, v[5].z);
    glVertex3f(v[4].x, v[4].y, v[4].z);
    glVertex3f(v[7].x, v[7].y, v[7].z);
    glVertex3f(v[6].x, v[6].y, v[6].z);

    // Mặt trái (đỉnh 4, 0, 3, 7) - Màu Xanh dương
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(v[4].x, v[4].y, v[4].z);
    glVertex3f(v[0].x, v[0].y, v[0].z);
    glVertex3f(v[3].x, v[3].y, v[3].z);
    glVertex3f(v[7].x, v[7].y, v[7].z);

    // Mặt phải (đỉnh 1, 5, 6, 2) - Màu Vàng
    glColor3f(1.0f, 1.0f, 0.0f);
    glVertex3f(v[1].x, v[1].y, v[1].z);
    glVertex3f(v[5].x, v[5].y, v[5].z);
    glVertex3f(v[6].x, v[6].y, v[6].z);
    glVertex3f(v[2].x, v[2].y, v[2].z);

    // Mặt trên (đỉnh 3, 2, 6, 7) - Màu Cyan
    glColor3f(0.0f, 1.0f, 1.0f);
    glVertex3f(v[3].x, v[3].y, v[3].z);
    glVertex3f(v[2].x, v[2].y, v[2].z);
    glVertex3f(v[6].x, v[6].y, v[6].z);
    glVertex3f(v[7].x, v[7].y, v[7].z);

    // Mặt dưới (đỉnh 4, 5, 1, 0) - Màu Magenta
    glColor3f(1.0f, 0.0f, 1.0f);
    glVertex3f(v[4].x, v[4].y, v[4].z);
    glVertex3f(v[5].x, v[5].y, v[5].z);
    glVertex3f(v[1].x, v[1].y, v[1].z);
    glVertex3f(v[0].x, v[0].y, v[0].z);

    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    // Mảng lưu trữ các đỉnh sau khi biến đổi
    Point3D transformedVertices[8];

    // Áp dụng các phép quay cho từng đỉnh
    for(int i = 0; i < 8; i++) {
        Point3D p = cubeVertices[i];
        
        // Quay quanh X
        p = rotateX(p, thetaX);
        // Quay tiếp quanh Y
        p = rotateY(p, thetaY);
        // Quay tiếp quanh Z
        p = rotateZ(p, thetaZ);

        transformedVertices[i] = p;
    }

    // Vẽ hình lập phương với tọa độ mới
    drawCube(transformedVertices);

    glutSwapBuffers();
}

void init() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glEnable(GL_DEPTH_TEST); // Bật kiểm tra độ sâu để hình không bị lỗi hiển thị mặt

    // Thiết lập phép chiếu trực giao để nhìn thấy vật thể tại gốc tọa độ
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-2.0, 2.0, -2.0, 2.0, -2.0, 2.0); // Không gian quan sát
}

void keyboard(unsigned char key, int x, int y) {
    float angleStep = 0.1f; // Tốc độ quay (radian)

    switch(key) {
        case 'x': thetaX += angleStep; break;
        case 'X': thetaX -= angleStep; break;
        case 'y': thetaY += angleStep; break;
        case 'Y': thetaY -= angleStep; break;
        case 'z': thetaZ += angleStep; break;
        case 'Z': thetaZ -= angleStep; break;
        case 27: exit(0); // ESC
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Lab 4.1: Phep quay 3D thu cong (Manual Math)");
    
    init();
    
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    
    std::cout << "Huong dan:\n";
    std::cout << "Nhan x/X de quay truc Ox\n";
    std::cout << "Nhan y/Y de quay truc Oy\n";
    std::cout << "Nhan z/Z de quay truc Oz\n";

    glutMainLoop();
    return 0;
}