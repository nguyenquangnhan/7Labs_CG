
#include <GL/glut.h>
#include <cmath>
#include <vector>
#include <algorithm>
#include <cstdio>

struct Vec4 {
    float x, y, z, w;
};

struct Color {
    float r, g, b;
};

struct FaceType {
    int nFace;
    int indexFace[10];
};

struct FaceModel {
    int numVertex, numFace;
    Vec4 vertex[20];
    FaceType face[10];
};

struct PolygonShape {
    std::vector<Vec4> vertices;
    Color color;
    float avgZ;
    
    void calculateAvgZ() {
        avgZ = 0;
        for (size_t i = 0; i < vertices.size(); i++) {
            avgZ += vertices[i].z;
        }
        avgZ /= vertices.size();
    }
};

// Hình chóp - Khởi tạo trực tiếp
FaceModel pyramid = {
    5, 5,  // numVertex, numFace
    {
        // vertex[20]: {x, y, z, w}
        {0, 1.2, 0, 1},      // 0: Đỉnh
        {-1, -1, 1, 1},      // 1
        {1, -1, 1, 1},       // 2
        {1, -1, -1, 1},      // 3
        {-1, -1, -1, 1}      // 4
    },
    {
        // face[10]: {nFace, {indexFace}}
        {3, {0, 1, 2}},      // Mặt trước
        {3, {0, 2, 3}},      // Mặt phải
        {3, {0, 3, 4}},      // Mặt sau
        {3, {0, 4, 1}},      // Mặt trái
        {4, {1, 2, 3, 4}}    // Đáy
    }
};

// Hình hộp - Khởi tạo trực tiếp
FaceModel cube = {
    8, 6,  // numVertex, numFace
    {
        // vertex[20]: {x, y, z, w} - dịch sang phải 3 đơn vị
        {-0.8 + 3, 1.2, 0.8, 1},     // 0: Trên trước trái
        {0.8 + 3, 1.2, 0.8, 1},      // 1: Trên trước phải
        {0.8 + 3, 1.2, -0.8, 1},     // 2: Trên sau phải
        {-0.8 + 3, 1.2, -0.8, 1},    // 3: Trên sau trái
        {-0.8 + 3, -0.5, 0.8, 1},    // 4: Dưới trước trái
        {0.8 + 3, -0.5, 0.8, 1},     // 5: Dưới trước phải
        {0.8 + 3, -0.5, -0.8, 1},    // 6: Dưới sau phải
        {-0.8 + 3, -0.5, -0.8, 1}    // 7: Dưới sau trái
    },
    {
        // face[10]: {nFace, {indexFace}}
        {4, {0, 1, 2, 3}},   // Mặt trên
        {4, {4, 5, 6, 7}},   // Mặt dưới
        {4, {0, 1, 5, 4}},   // Mặt trước
        {4, {2, 3, 7, 6}},   // Mặt sau
        {4, {0, 3, 7, 4}},   // Mặt trái
        {4, {1, 2, 6, 5}}    // Mặt phải
    }
};

// Màu cho hình chóp (5 mặt)
Color pyramidColors[5] = {
    {0.2f, 0.5f, 0.95f},   // Xanh dương
    {0.9f, 0.3f, 0.85f},   // Hồng tím
    {0.9f, 0.2f, 0.2f},    // Đỏ
    {0.3f, 0.9f, 0.5f},    // Xanh lá
    {1.0f, 0.85f, 0.2f}    // Vàng
};

// Màu cho hình hộp (6 mặt)
Color cubeColors[6] = {
    {1.0f, 1.0f, 0.95f},   // Trắng kem
    {0.6f, 0.45f, 0.3f},   // Nâu
    {1.0f, 0.6f, 0.2f},    // Cam
    {0.85f, 0.3f, 0.3f},   // Đỏ đậm
    {0.95f, 0.5f, 0.75f},  // Hồng
    {0.4f, 0.85f, 0.95f}   // Cyan
};


std::vector<PolygonShape> polygons;
float angleX = 25.0f;
float angleY = 35.0f;
float zoom = 6.5f;

// HÀM SO SÁNH ĐỂ SẮP XẾP THEO ĐỘ SÂU
bool compareByDepth(const PolygonShape& a, const PolygonShape& b) {
    return a.avgZ > b.avgZ;  // Z lớn (xa) vẽ trước
}

// CHUYỂN FACEMODEL THÀNH POLYGONS
void convertModelToPolygons(const FaceModel& model, const Color colors[]) {
    for (int i = 0; i < model.numFace; i++) {
        PolygonShape poly;
        
        for (int j = 0; j < model.face[i].nFace; j++) {
            int idx = model.face[i].indexFace[j];
            poly.vertices.push_back(model.vertex[idx]);
        }
        
        poly.color = colors[i];
        poly.calculateAvgZ();
        polygons.push_back(poly);
    }
}

// KHỞI TẠO TẤT CẢ POLYGONS
void initPolygons() {
    polygons.clear();
    convertModelToPolygons(pyramid, pyramidColors);
    convertModelToPolygons(cube, cubeColors);
}

// VẼ MỘT ĐA GIÁC
void drawPolygon(const PolygonShape& poly) {
    // Vẽ mặt
    glColor3f(poly.color.r, poly.color.g, poly.color.b);
    glBegin(GL_POLYGON);
    for (size_t i = 0; i < poly.vertices.size(); i++) {
        glVertex3f(poly.vertices[i].x, poly.vertices[i].y, poly.vertices[i].z);
    }
    glEnd();
    
    // Vẽ viền đen
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.5f);
    glBegin(GL_LINE_LOOP);
    for (size_t i = 0; i < poly.vertices.size(); i++) {
        glVertex3f(poly.vertices[i].x, poly.vertices[i].y, poly.vertices[i].z);
    }
    glEnd();
}

// TÍNH LẠI ĐỘ SÂU SAU BIẾN ĐỔI
void applyTransformations() {
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(0, 0, zoom, 0, 0, 0, 0, 1, 0);
    glRotatef(angleX, 1, 0, 0);
    glRotatef(angleY, 0, 1, 0);
    
    GLfloat modelview[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, modelview);
    
    // Tính Z trong không gian camera
    for (size_t p = 0; p < polygons.size(); p++) {
        polygons[p].avgZ = 0;
        for (size_t v = 0; v < polygons[p].vertices.size(); v++) {
            float transformedZ = modelview[2] * polygons[p].vertices[v].x + 
                                modelview[6] * polygons[p].vertices[v].y + 
                                modelview[10] * polygons[p].vertices[v].z + 
                                modelview[14];
            polygons[p].avgZ += transformedZ;
        }
        polygons[p].avgZ /= polygons[p].vertices.size();
    }
}

// HÀM HIỂN THỊ - DEEP SORTING

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    applyTransformations();
    
    // ===== THUẬT TOÁN DEEP SORTING =====
    // Bước 1: Sắp xếp theo Z giảm dần (xa -> gần)
    std::sort(polygons.begin(), polygons.end(), compareByDepth);
    
    // Bước 2: Vẽ từ xa đến gần (Painter's Algorithm)
    for (size_t i = 0; i < polygons.size(); i++) {
        drawPolygon(polygons[i]);
    }
    
    // Hiển thị hướng dẫn
    glColor3f(1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    glRasterPos2f(10, 580);
    const char* info = "Deep Sorting | Arrows: Rotate | +/-: Zoom | R: Reset";
    for (const char* c = info; *c; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }
    
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    
    glutSwapBuffers();
}


// XỬ LÝ BÀN PHÍM

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case '+': case '=': zoom -= 0.5f; if (zoom < 2) zoom = 2; break;
        case '-': case '_': zoom += 0.5f; if (zoom > 15) zoom = 15; break;
        case 'r': case 'R': angleX = 25; angleY = 35; zoom = 6.5f; break;
        case 27: exit(0);
    }
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP:    angleX -= 5; break;
        case GLUT_KEY_DOWN:  angleX += 5; break;
        case GLUT_KEY_LEFT:  angleY -= 5; break;
        case GLUT_KEY_RIGHT: angleY += 5; break;
    }
    glutPostRedisplay();
}

// KHỞI TẠO OPENGL
void init() {
    glClearColor(0.15f, 0.15f, 0.2f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, 800.0 / 600.0, 0.1, 100.0);
    
    initPolygons();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w / h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

// MAIN


int main(int argc, char** argv) {
  
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Deep Sorting Algorithm");
    
    init();
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    
    glutMainLoop();
    return 0;
}