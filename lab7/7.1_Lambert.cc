#include <GL/glut.h>
#include <math.h>
#include <iostream>

struct Point3D { float x, y, z; };

// --- DỮ LIỆU ĐỀ BÀI (HÌNH ẢNH BẠN CUNG CẤP) ---
// Mặt phẳng ABCD
Point3D A = {0.0f, 0.0f, 0.0f};
Point3D B = {4.0f, 0.0f, 0.0f};
Point3D C = {4.0f, 8.0f, 0.0f};
Point3D D = {0.0f, 8.0f, 0.0f};

// Giả định nguồn sáng (Vì đề bài Gouraud cho sẵn cường độ tại đỉnh, 
// còn Lambert cần vị trí nguồn sáng để tính góc)
Point3D LightPos = { 2.0f, 4.0f, 10.0f }; // Đặt đèn ở trước tâm hình chữ nhật

// Các hệ số ánh sáng (Mô phỏng)
float Is = 1.0f; // Cường độ nguồn sáng
float Ia = 0.2f; // Cường độ môi trường
float kd = 0.8f; // Hệ số khuếch tán
float ka = 0.5f; // Hệ số môi trường

// Camera
float rotX = 0.0f, rotY = 0.0f;
float zoom = 1.0f;

// --- CÁC HÀM TOÁN HỌC VECTƠ (THỦ CÔNG) ---

// 1. Trừ hai vectơ (p1 - p2)
Point3D vectorSub(Point3D p1, Point3D p2) {
    return {p1.x - p2.x, p1.y - p2.y, p1.z - p2.z};
}

// 2. Tính độ dài vectơ
float vectorLength(Point3D v) {
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// 3. Chuẩn hóa vectơ (Về độ dài 1)
Point3D normalize(Point3D v) {
    float len = vectorLength(v);
    if (len == 0) return {0, 0, 0};
    return {v.x / len, v.y / len, v.z / len};
}

// 4. Tích có hướng (Cross Product) -> Tìm pháp tuyến mặt phẳng
Point3D crossProduct(Point3D u, Point3D v) {
    return {
        u.y * v.z - u.z * v.y,
        u.z * v.x - u.x * v.z,
        u.x * v.y - u.y * v.x
    };
}

// 5. Tích vô hướng (Dot Product) -> Tính góc cos(theta)
float dotProduct(Point3D u, Point3D v) {
    return u.x * v.x + u.y * v.y + u.z * v.z;
}

// --- THUẬT TOÁN LAMBERT ---
// Tính toán I duy nhất cho toàn bộ mặt phẳng ABCD
float calculateLambertIntensity() {
    // Bước 1: Tìm tâm mặt phẳng (lấy điểm đại diện để tính vector L)
    Point3D Center;
    Center.x = (A.x + B.x + C.x + D.x) / 4.0f;
    Center.y = (A.y + B.y + C.y + D.y) / 4.0f;
    Center.z = (A.z + B.z + C.z + D.z) / 4.0f;

    // Bước 2: Tính vectơ pháp tuyến bề mặt (N)
    // N = Vector(AB) x Vector(AD)
    Point3D u = vectorSub(B, A); // AB
    Point3D v = vectorSub(D, A); // AD
    Point3D N = normalize(crossProduct(u, v)); // Pháp tuyến đơn vị

    // Bước 3: Tính vectơ hướng sáng L (Từ tâm mặt phẳng đến đèn)
    Point3D LVector = vectorSub(LightPos, Center);
    Point3D L = normalize(LVector); // Hướng sáng đơn vị

    // Bước 4: Tính cos(theta) = N . L
    float cosTheta = dotProduct(N, L);
    
    // Nếu cos < 0 (đèn ở sau lưng mặt phẳng) thì coi như tối đen (0)
    if (cosTheta < 0) cosTheta = 0.0f;

    // Bước 5: Áp dụng công thức Lambert [I = Ia*ka + Is*kd*cos(theta)]
    float I = (Ia * ka) + (Is * kd * cosTheta);

    // Giới hạn cường độ max là 1.0
    if (I > 1.0f) I = 1.0f;

    return I;
}

// --- OPENGL DISPLAY ---

void init() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glEnable(GL_DEPTH_TEST);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Camera nhìn vào tâm hình chữ nhật (x=2, y=4)
    gluLookAt(2.0, 4.0, 15.0, 
              2.0, 4.0, 0.0, 
              0.0, 1.0, 0.0);
    
    // Xoay toàn bộ không gian để thấy sự thay đổi ánh sáng trên bề mặt
    // (Lưu ý: Trong thực tế Lambert tính toán dựa trên World Space, ở đây ta xoay ModelView)
    glRotatef(rotX, 1.0, 0.0, 0.0);
    glRotatef(rotY, 0.0, 1.0, 0.0);
    glScalef(zoom, zoom, zoom);

    // --- VẼ NGUỒN SÁNG (Điểm màu vàng để dễ hình dung) ---
    glPointSize(10.0);
    glBegin(GL_POINTS);
        glColor3f(1.0, 1.0, 0.0);
        glVertex3f(LightPos.x, LightPos.y, LightPos.z);
    glEnd();

    // --- TÍNH TOÁN & VẼ MẶT PHẲNG ---
    
    // 1. Tính cường độ sáng Lambert (Chỉ tính 1 lần cho cả mặt)
    float intensity = calculateLambertIntensity();

    // 2. Tô màu đó cho toàn bộ mặt phẳng
    glColor3f(intensity, intensity, intensity); 

    // 3. Vẽ hình chữ nhật ABCD
    glBegin(GL_QUADS);
        glVertex3f(A.x, A.y, A.z);
        glVertex3f(B.x, B.y, B.z);
        glVertex3f(C.x, C.y, C.z);
        glVertex3f(D.x, D.y, D.z);
    glEnd();
    
    // Vẽ viền trắng để dễ nhìn khung
    glColor3f(1.0, 1.0, 1.0);
    glBegin(GL_LINE_LOOP);
        glVertex3f(A.x, A.y, A.z);
        glVertex3f(B.x, B.y, B.z);
        glVertex3f(C.x, C.y, C.z);
        glVertex3f(D.x, D.y, D.z);
    glEnd();

    glutSwapBuffers();
}

// Điều khiển
void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP:    rotX -= 5.0f; break;
        case GLUT_KEY_DOWN:  rotX += 5.0f; break;
        case GLUT_KEY_LEFT:  rotY -= 5.0f; break;
        case GLUT_KEY_RIGHT: rotY += 5.0f; break;
    }
    glutPostRedisplay();
}

// Di chuyển đèn để test Lambert
void keyboard(unsigned char key, int x, int y) {
    switch(key) {
        case 'w': LightPos.y += 1.0f; break;
        case 's': LightPos.y -= 1.0f; break;
        case 'a': LightPos.x -= 1.0f; break;
        case 'd': LightPos.x += 1.0f; break;
        case 'q': LightPos.z += 1.0f; break; // Xa
        case 'e': LightPos.z -= 1.0f; break; // Gần
    }
    glutPostRedisplay();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w / h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Lambert Shading (Flat Shading)");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(specialKeys);
    glutKeyboardFunc(keyboard);

    std::cout << "--- HUONG DAN LAMBERT ---\n";
    std::cout << "Phim Mui ten: Xoay vat the.\n";
    std::cout << "Phim W, A, S, D, Q, E: Di chuyen den (Diem vang).\n";
    std::cout << "Quan sat: Mau sac thay doi DONG NHAT tren toan bo mat phang.\n";

    glutMainLoop();
    return 0;
}