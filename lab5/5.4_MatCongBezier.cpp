#include <GL/glut.h>
#include <math.h>
#include <stdio.h>

// Cấu trúc điểm 3D (Mặt cong cần toạ độ Z)
typedef struct {
    float x, y, z;
} Point3D;

// Biến toàn cục điều khiển xoay camera
float rotX = 30.0f;
float rotY = -45.0f;

// Khai báo lưới điểm kiểm soát 4x4 (n=3, m=3)
#define N 3
#define M 3
Point3D CtrlPoints[N+1][M+1] = {
    // Hàng 0
    {{-2.0, -2.0, 0.0}, {-1.0, -2.0, 1.0}, {1.0, -2.0, 1.0}, {2.0, -2.0, 0.0}},
    // Hàng 1
    {{-2.0, -1.0, 0.0}, {-1.0, -1.0, 3.0}, {1.0, -1.0, 3.0}, {2.0, -1.0, 0.0}},
    // Hàng 2
    {{-2.0,  1.0, 0.0}, {-1.0,  1.0, 3.0}, {1.0,  1.0, 3.0}, {2.0,  1.0, 0.0}},
    // Hàng 3
    {{-2.0,  2.0, 0.0}, {-1.0,  2.0, 1.0}, {1.0,  2.0, 1.0}, {2.0,  2.0, 0.0}}
};

//-----------------------------------------
// CÁC HÀM TOÁN HỌC (GIỮ NGUYÊN CỦA BẠN)
//-----------------------------------------
long GT(int n) {
    long gt;
    if (n==0) gt=1;
    else {
        gt=1;
        for (int i=1;i<=n;i++) gt=gt*i;
    }
    return gt;
}

double LT(double coso, int mu) {
    double lt;
    if (mu==0) lt=1;
    else {
        lt=1;
        for (int i=1;i<=mu;i++) lt=lt*coso;
    }
    return lt;
}

int CKN(int n, int k) {
    long gtn, gtk, gtnk;
    int ckn;
    gtn = GT(n); gtk = GT(k); gtnk = GT(n-k);
    ckn = gtn/(gtk*gtnk);
    return ckn;
}

double BNK(double t, int k, int n) {
    double b;
    b = CKN(n,k) * LT(1-t, n-k) * LT(t, k);
    return b;
}

//-----------------------------------------
// HÀM TÍNH ĐIỂM TRÊN MẶT CONG
//-----------------------------------------
// P(u,v) = Sigma Sigma P[i][j] * Bi(u) * Bj(v)
Point3D TptSurface(Point3D p[N+1][M+1], int n, int m, double u, double v) {
    Point3D pt;
    pt.x = 0; pt.y = 0; pt.z = 0;
    
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= m; j++) {
            // Tính Bernstein cho hướng u và hướng v
            double Bu = BNK(u, i, n);
            double Bv = BNK(v, j, m);
            
            // Cộng dồn tọa độ
            pt.x += p[i][j].x * Bu * Bv;
            pt.y += p[i][j].y * Bu * Bv;
            pt.z += p[i][j].z * Bu * Bv;
        }
    }
    return pt;
}

//-----------------------------------------
// HÀM VẼ
//-----------------------------------------
void VeMatCongBezier() {
    int div = 30; // Độ mịn lưới
    double step = 1.0 / div;

    // 1. Vẽ các điểm kiểm soát (Màu đỏ)
    glColor3f(1.0, 0.0, 0.0);
    glPointSize(5.0);
    glBegin(GL_POINTS);
    for (int i = 0; i <= N; i++) {
        for (int j = 0; j <= M; j++) {
            glVertex3f(CtrlPoints[i][j].x, CtrlPoints[i][j].y, CtrlPoints[i][j].z);
        }
    }
    glEnd();

    // 2. Vẽ khung lưới kiểm soát (Màu vàng) để dễ nhìn cấu trúc
    glColor3f(1.0, 1.0, 0.0); 
    for (int i = 0; i <= N; i++) {
        glBegin(GL_LINE_STRIP);
        for (int j = 0; j <= M; j++) glVertex3f(CtrlPoints[i][j].x, CtrlPoints[i][j].y, CtrlPoints[i][j].z);
        glEnd();
    }
    for (int j = 0; j <= M; j++) {
        glBegin(GL_LINE_STRIP);
        for (int i = 0; i <= N; i++) glVertex3f(CtrlPoints[i][j].x, CtrlPoints[i][j].y, CtrlPoints[i][j].z);
        glEnd();
    }

    // 3. Vẽ mặt cong Bezier (Màu trắng)
    glColor3f(1.0, 1.0, 1.0);
    
    // Vẽ các đường dọc theo u
    for (double u = 0; u <= 1.0; u += step) {
        glBegin(GL_LINE_STRIP);
        for (double v = 0; v <= 1.001; v += step) {
            Point3D pt = TptSurface(CtrlPoints, N, M, u, v);
            glVertex3f(pt.x, pt.y, pt.z);
        }
        glEnd();
    }

    // Vẽ các đường ngang theo v
    for (double v = 0; v <= 1.0; v += step) {
        glBegin(GL_LINE_STRIP);
        for (double u = 0; u <= 1.001; u += step) {
            Point3D pt = TptSurface(CtrlPoints, N, M, u, v);
            glVertex3f(pt.x, pt.y, pt.z);
        }
        glEnd();
    }
}

void Mydisplay() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    // Thiết lập Camera nhìn vào tâm
    gluLookAt(0.0, 0.0, 8.0,  // Vị trí mắt
              0.0, 0.0, 0.0,  // Điểm nhìn
              0.0, 1.0, 0.0); // Hướng lên trên
    
    // Xoay không gian để nhìn thấy độ cong 3D
    glRotatef(rotX, 1.0, 0.0, 0.0);
    glRotatef(rotY, 0.0, 1.0, 0.0);

    VeMatCongBezier();
    
    glFlush();
}

// Hàm xử lý phím mũi tên để xoay mặt cong
void SpecialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP:    rotX -= 5.0f; break;
        case GLUT_KEY_DOWN:  rotX += 5.0f; break;
        case GLUT_KEY_LEFT:  rotY -= 5.0f; break;
        case GLUT_KEY_RIGHT: rotY += 5.0f; break;
    }
    glutPostRedisplay();
}

void Reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Dùng phối cảnh 3D thay vì Ortho2D
    gluPerspective(45.0, (float)w/h, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char* arg[]) {
    glutInit(&argc, arg);
    // Thêm GLUT_DEPTH để xử lý chiều sâu
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH); 
    glutInitWindowSize(800, 600);
    glutCreateWindow("Ve Mat Cong Bezier");
    
    glEnable(GL_DEPTH_TEST); // Bật kiểm tra chiều sâu
    glClearColor(0, 0, 0, 0); // Màu nền đen

    glutDisplayFunc(Mydisplay);
    glutReshapeFunc(Reshape);
    glutSpecialFunc(SpecialKeys); // Đăng ký hàm phím mũi tên
    
    printf("Su dung phim MUI TEN de xoay mat cong.\n");

    glutMainLoop();
    return 0;
}