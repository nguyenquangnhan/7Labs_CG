#include <GL/glut.h>
#include <algorithm>
#include <cmath>
#include <limits>
#include <cstdio>

#define SCREEN_WIDTH  600
#define SCREEN_HEIGHT 600

// --- CẤU TRÚC DỮ LIỆU THEO YÊU CẦU ---
struct Vec4 {
    float x, y, z, w;
};

struct FaceType {
    int nFace;           // Số đỉnh của mặt
    int indexFace[10];   // Chỉ số các đỉnh
};

struct FaceModel {
    int numVertex, numFace;   // Số đỉnh, số mặt
    Vec4 vertex[20];          // Danh sách đỉnh
    FaceType face[10];        // Danh sách mặt
};

// --- KHỞI TẠO MODEL HÌNH CHÓP ---
FaceModel model = {
    5, 5,  // numVertex = 5, numFace = 5
    {
        // Các đỉnh: {x, y, z, w}
        {0, 1, 0, 1},       // 0: Đỉnh chóp (E)
        {-1, -1, 1, 1},     // 1: A
        {1, -1, 1, 1},      // 2: B  
        {1, -1, -1, 1},     // 3: C
        {-1, -1, -1, 1}     // 4: D
    },
    {
        // Các mặt: {số đỉnh, {chỉ số đỉnh}}
        {3, {0, 1, 2}},     
        {3, {0, 2, 3}},    
        {3, {0, 3, 4}},     
        {3, {0, 4, 1}},     
        {4, {1, 2, 3, 4}}   
    }
};

// Màu cho từng mặt
float faceColors[10][3] = {
    {1.0f, 0.0f, 0.0f},   // Mặt 0: Đỏ
    {0.0f, 1.0f, 0.0f},   // Mặt 1: Xanh lá
    {0.0f, 0.0f, 1.0f},   // Mặt 2: Xanh dương
    {1.0f, 1.0f, 0.0f},   // Mặt 3: Vàng
    {1.0f, 0.0f, 1.0f},   // Mặt 4: Tím (đáy)
};

// --- BỘ ĐỆM ---
float zBuffer[SCREEN_HEIGHT][SCREEN_WIDTH];
unsigned char frameBuffer[SCREEN_HEIGHT][SCREEN_WIDTH][3];

// Biến điều khiển
float angleY = 30.0f;
float angleX = 20.0f;
float cameraDist = 5.0f;
bool useZBuffer = true;

// --- TOÁN HỌC ---
struct Vec3 { float x, y, z; };

Vec3 crossProduct(Vec3 a, Vec3 b) {
    return {a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x};
}

Vec3 sub(Vec3 a, Vec3 b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

float edgeFunction(const Vec3& a, const Vec3& b, const Vec3& c) {
    return (b.x - a.x)*(c.y - a.y) - (b.y - a.y)*(c.x - a.x);
}

// --- KHỞI TẠO BỘ ĐỆM ---
void clearBuffers() {
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            zBuffer[y][x] = std::numeric_limits<float>::max();
            frameBuffer[y][x][0] = 30;
            frameBuffer[y][x][1] = 30;
            frameBuffer[y][x][2] = 30;
        }
    }
}

// --- CHIẾU 3D -> 2D ---
Vec3 project(Vec4 v) {
    // Xoay trục Y
    float radY = angleY * 3.14159f / 180.0f;
    float x1 = v.x * cos(radY) + v.z * sin(radY);
    float z1 = -v.x * sin(radY) + v.z * cos(radY);
    float y1 = v.y;

    // Xoay trục X
    float radX = angleX * 3.14159f / 180.0f;
    float y2 = y1 * cos(radX) - z1 * sin(radX);
    float z2 = y1 * sin(radX) + z1 * cos(radX);
    float x2 = x1;

    z2 -= cameraDist;

    // Chiếu phối cảnh
    float fov = 500.0f;
    float depth = std::abs(z2);
    if (depth < 0.1f) depth = 0.1f;

    float x_proj = (x2 / depth) * fov + SCREEN_WIDTH / 2;
    float y_proj = (y2 / depth) * fov + SCREEN_HEIGHT / 2;

    return {x_proj, y_proj, depth};
}

// --- VẼ TAM GIÁC VỚI Z-BUFFER ---
void drawTriangle(Vec3 p0, Vec3 p1, Vec3 p2, float r, float g, float b) {
    Vec3 u = sub(p1, p0);
    Vec3 v = sub(p2, p0);
    Vec3 N = crossProduct(u, v);
    float A = N.x, B = N.y, C = N.z;

    if (C < 0) {
        std::swap(p1, p2);
        u = sub(p1, p0);
        v = sub(p2, p0);
        N = crossProduct(u, v);
        A = N.x; B = N.y; C = N.z;
    }

    if (std::abs(C) < 1e-5) return;
    float D = -(A * p0.x + B * p0.y + C * p0.z);

    int minX = std::max(0, (int)std::min({p0.x, p1.x, p2.x}));
    int minY = std::max(0, (int)std::min({p0.y, p1.y, p2.y}));
    int maxX = std::min(SCREEN_WIDTH - 1, (int)std::max({p0.x, p1.x, p2.x}));
    int maxY = std::min(SCREEN_HEIGHT - 1, (int)std::max({p0.y, p1.y, p2.y}));

    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
            Vec3 p = {(float)x, (float)y, 0};

            bool inside = true;
            if (edgeFunction(p0, p1, p) < 0) inside = false;
            if (edgeFunction(p1, p2, p) < 0) inside = false;
            if (edgeFunction(p2, p0, p) < 0) inside = false;

            if (inside) {
                float z = -(A * x + B * y + D) / C;

                if (useZBuffer) {
                    if (z < zBuffer[y][x]) {
                        zBuffer[y][x] = z;
                        frameBuffer[y][x][0] = (unsigned char)(r * 255);
                        frameBuffer[y][x][1] = (unsigned char)(g * 255);
                        frameBuffer[y][x][2] = (unsigned char)(b * 255);
                    }
                } else {
                    frameBuffer[y][x][0] = (unsigned char)(r * 255);
                    frameBuffer[y][x][1] = (unsigned char)(g * 255);
                    frameBuffer[y][x][2] = (unsigned char)(b * 255);
                }
            }
        }
    }
}

// --- VẼ MỘT MẶT (CÓ THỂ LÀ TAM GIÁC HOẶC ĐA GIÁC) ---
void drawFace(int faceIndex) {
    FaceType& face = model.face[faceIndex];
    float r = faceColors[faceIndex][0];
    float g = faceColors[faceIndex][1];
    float b = faceColors[faceIndex][2];

    // Chiếu các đỉnh của mặt
    Vec3 projectedVertices[10];
    for (int i = 0; i < face.nFace; i++) {
        int vertexIndex = face.indexFace[i];
        projectedVertices[i] = project(model.vertex[vertexIndex]);
    }

    // Chia đa giác thành các tam giác (Fan triangulation)
    // Tam giác 1: đỉnh 0, 1, 2
    // Tam giác 2: đỉnh 0, 2, 3
    // ...
    for (int i = 1; i < face.nFace - 1; i++) {
        drawTriangle(
            projectedVertices[0],
            projectedVertices[i],
            projectedVertices[i + 1],
            r, g, b
        );
    }
}

// --- VẼ ĐƯỜNG THẲNG (Trục tọa độ) ---
void drawLine(Vec4 p1, Vec4 p2, float r, float g, float b) {
    Vec3 proj1 = project(p1);
    Vec3 proj2 = project(p2);
    int x0 = (int)proj1.x, y0 = (int)proj1.y;
    int x1 = (int)proj2.x, y1 = (int)proj2.y;
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy, e2;

    while (true) {
        if (x0 >= 0 && x0 < SCREEN_WIDTH && y0 >= 0 && y0 < SCREEN_HEIGHT) {
            frameBuffer[y0][x0][0] = (unsigned char)(r * 255);
            frameBuffer[y0][x0][1] = (unsigned char)(g * 255);
            frameBuffer[y0][x0][2] = (unsigned char)(b * 255);
        }
        if (x0 == x1 && y0 == y1) break;
        e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

void display() {
    clearBuffers();

    // 1. Vẽ trục tọa độ
    Vec4 origin = {0, 0, 0, 1};
    drawLine(origin, {2.5f, 0, 0, 1}, 1, 0, 0);  // X - Đỏ
    drawLine(origin, {0, 2.5f, 0, 1}, 0, 1, 0);  // Y - Xanh lá
    drawLine(origin, {0, 0, 2.5f, 1}, 0, 0, 1);  // Z - Xanh dương

    // 2. Vẽ tất cả các mặt của model
    printf("\n=== VE HINH CHOP ===\n");
    printf("So dinh: %d, So mat: %d\n", model.numVertex, model.numFace);
    
    for (int i = 0; i < model.numFace; i++) {
        printf("Mat %d: %d dinh [", i, model.face[i].nFace);
        for (int j = 0; j < model.face[i].nFace; j++) {
            printf("%d", model.face[i].indexFace[j]);
            if (j < model.face[i].nFace - 1) printf(", ");
        }
        printf("]\n");
        
        drawFace(i);
    }

    // 3. Hiển thị ra màn hình
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, SCREEN_WIDTH, 0, SCREEN_HEIGHT);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glRasterPos2i(0, 0);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glDrawPixels(SCREEN_WIDTH, SCREEN_HEIGHT, GL_RGB, GL_UNSIGNED_BYTE, frameBuffer);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    // Text hướng dẫn
    glColor3f(1, 1, 1);
    glRasterPos2i(10, SCREEN_HEIGHT - 20);
    char msg[100];
    sprintf(msg, "Z-Buffer: %s | Arrows: Rotate | W/S: Zoom | D: Toggle", 
            useZBuffer ? "ON" : "OFF");
    for (char* c = msg; *c; c++) 
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);

    glutSwapBuffers();
}

void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_LEFT:  angleY -= 5; break;
        case GLUT_KEY_RIGHT: angleY += 5; break;
        case GLUT_KEY_UP:    angleX -= 5; break;
        case GLUT_KEY_DOWN:  angleX += 5; break;
    }
    glutPostRedisplay();
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'd': case 'D': 
            useZBuffer = !useZBuffer; 
            printf("\nZ-Buffer: %s\n", useZBuffer ? "BAT" : "TAT");
            break;
        case 'w': case 'W': cameraDist -= 0.5; break;
        case 's': case 'S': cameraDist += 0.5; break;
        case 27: exit(0);
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
  
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    glutCreateWindow("Z-Buffer");
    glDisable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutSpecialFunc(specialKeys);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}