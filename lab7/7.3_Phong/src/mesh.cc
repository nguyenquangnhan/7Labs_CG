#include "mesh.h"

const float PI = 3.14159265359f;

void createSphere(vector<float>& vertices, vector<unsigned int>& indices, unsigned int sectorCount, unsigned int stackCount) {
    float sectorStep = 2 * PI / sectorCount;
    float stackStep = PI / stackCount;

    for (unsigned int i = 0; i <= stackCount; ++i) {
        float stackAngle = PI / 2 - i * stackStep;
        float xy = cosf(stackAngle);
        float z = sinf(stackAngle);

        for (unsigned int j = 0; j <= sectorCount; ++j) {
            float sectorAngle = j * sectorStep;
            float x = xy * cosf(sectorAngle);
            float y = xy * sinf(sectorAngle);

            // Vị trí (x, y, z)
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);

            // Pháp tuyến (x, y, z) - giống hệt vị trí vì là hình cầu tâm O
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);
        }
    }

    unsigned int k1, k2;
    for (unsigned int i = 0; i < stackCount; ++i) {
        k1 = i * (sectorCount + 1);
        k2 = k1 + sectorCount + 1;
        for (unsigned int j = 0; j < sectorCount; ++j, ++k1, ++k2) {
            if (i != 0) {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }
            if (i != (stackCount - 1)) {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }
}


void createCube(vector<float>& vertices, vector<unsigned int>& indices)
{
    // Dữ liệu đỉnh (vertex data) cho hình lập phương
    // Định dạng: [Vị trí X, Y, Z,  Pháp tuyến X, Y, Z]
    //
    // Chúng ta có 24 đỉnh (6 mặt * 4 đỉnh) vì mỗi đỉnh ở góc phải được
    // định nghĩa 3 lần với 3 pháp tuyến khác nhau cho 3 mặt mà nó thuộc về.

    float cubeVertices[] = {
            // Vị trí (Pos)        // Pháp tuyến (Normal)
            // Mặt sau (Back face) - Normal: (0, 0, -1)
            -1.0f, -1.0f, -1.0f,  0.0f,  0.0f, -1.0f, // Đỉnh 0
            1.0f, -1.0f, -1.0f,  0.0f,  0.0f, -1.0f, // Đỉnh 1
            1.0f,  1.0f, -1.0f,  0.0f,  0.0f, -1.0f, // Đỉnh 2
            -1.0f,  1.0f, -1.0f,  0.0f,  0.0f, -1.0f, // Đỉnh 3

            // Mặt trước (Front face) - Normal: (0, 0, 1)
            -1.0f, -1.0f,  1.0f,  0.0f,  0.0f,  1.0f, // Đỉnh 4
            1.0f, -1.0f,  1.0f,  0.0f,  0.0f,  1.0f, // Đỉnh 5
            1.0f,  1.0f,  1.0f,  0.0f,  0.0f,  1.0f, // Đỉnh 6
            -1.0f,  1.0f,  1.0f,  0.0f,  0.0f,  1.0f, // Đỉnh 7

            // Mặt trái (Left face) - Normal: (-1, 0, 0)
            -1.0f,  1.0f,  1.0f, -1.0f,  0.0f,  0.0f, // Đỉnh 8
            -1.0f,  1.0f, -1.0f, -1.0f,  0.0f,  0.0f, // Đỉnh 9
            -1.0f, -1.0f, -1.0f, -1.0f,  0.0f,  0.0f, // Đỉnh 10
            -1.0f, -1.0f,  1.0f, -1.0f,  0.0f,  0.0f, // Đỉnh 11

            // Mặt phải (Right face) - Normal: (1, 0, 0)
            1.0f,  1.0f,  1.0f,  1.0f,  0.0f,  0.0f, // Đỉnh 12
            1.0f,  1.0f, -1.0f,  1.0f,  0.0f,  0.0f, // Đỉnh 13
            1.0f, -1.0f, -1.0f,  1.0f,  0.0f,  0.0f, // Đỉnh 14
            1.0f, -1.0f,  1.0f,  1.0f,  0.0f,  0.0f, // Đỉnh 15

            // Mặt dưới (Bottom face) - Normal: (0, -1, 0)
            -1.0f, -1.0f, -1.0f,  0.0f, -1.0f,  0.0f, // Đỉnh 16
            1.0f, -1.0f, -1.0f,  0.0f, -1.0f,  0.0f, // Đỉnh 17
            1.0f, -1.0f,  1.0f,  0.0f, -1.0f,  0.0f, // Đỉnh 18
            -1.0f, -1.0f,  1.0f,  0.0f, -1.0f,  0.0f, // Đỉnh 19

            // Mặt trên (Top face) - Normal: (0, 1, 0)
            -1.0f,  1.0f, -1.0f,  0.0f,  1.0f,  0.0f, // Đỉnh 20
            1.0f,  1.0f, -1.0f,  0.0f,  1.0f,  0.0f, // Đỉnh 21
            1.0f,  1.0f,  1.0f,  0.0f,  1.0f,  0.0f, // Đỉnh 22
            -1.0f,  1.0f,  1.0f,  0.0f,  1.0f,  0.0f  // Đỉnh 23
    };

    // Dữ liệu chỉ số (index data)
    // Mỗi 3 số là một tam giác. 6 số (2 tam giác) là một mặt vuông.
    unsigned int cubeIndices[] = {
            0,  1,  2,   2,  3,  0, // Mặt sau (dùng đỉnh 0, 1, 2, 3)
            4,  5,  6,   6,  7,  4, // Mặt trước (dùng đỉnh 4, 5, 6, 7)
            8,  9, 10,  10, 11,  8, // Mặt trái (dùng đỉnh 8, 9, 10, 11)
            12, 13, 14,  14, 15, 12, // Mặt phải (dùng đỉnh 12, 13, 14, 15)
            16, 17, 18,  18, 19, 16, // Mặt dưới (dùng đỉnh 16, 17, 18, 19)
            20, 21, 22,  22, 23, 20  // Mặt trên (dùng đỉnh 20, 21, 22, 23)
    };

    vertices.assign(cubeVertices, cubeVertices + sizeof(cubeVertices)/sizeof(float));
    indices.assign(cubeIndices, cubeIndices + sizeof(cubeIndices)/sizeof(unsigned int));
}

void createTorus(std::vector<float>& vertices,
                 std::vector<unsigned int>& indices,
                 float mainRadius, float tubeRadius,
                 unsigned int mainSegments, unsigned int tubeSegments)
{
    vertices.clear();
    indices.clear();

    float mainStep = 2 * PI / mainSegments;
    float tubeStep = 2 * PI / tubeSegments;

    for (unsigned int i = 0; i <= mainSegments; ++i) {
        float u = i * mainStep;
        float cosU = cosf(u);
        float sinU = sinf(u);

        for (unsigned int j = 0; j <= tubeSegments; ++j) {
            float v = j * tubeStep;
            float cosV = cosf(v);
            float sinV = sinf(v);

            // Tính vị trí đỉnh
            float x = (mainRadius + tubeRadius * cosV) * cosU;
            float y = (mainRadius + tubeRadius * cosV) * sinU;
            float z = tubeRadius * sinV;
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);

            // Tính vector pháp tuyến (Normal)
            // Đây là vector chỉ từ tâm của "ống" ra vị trí đỉnh
            float nx = cosV * cosU;
            float ny = cosV * sinU;
            float nz = sinV;
            vertices.push_back(nx);
            vertices.push_back(ny);
            vertices.push_back(nz);
        }
    }

    // Tính toán chỉ số (Indices) để ghép thành các hình chữ nhật (2 tam giác)
    for (unsigned int i = 0; i < mainSegments; ++i) {
        unsigned int k1 = i * (tubeSegments + 1);
        unsigned int k2 = k1 + tubeSegments + 1;

        for (unsigned int j = 0; j < tubeSegments; ++j, ++k1, ++k2) {
            indices.push_back(k1);
            indices.push_back(k2);
            indices.push_back(k1 + 1);

            indices.push_back(k1 + 1);
            indices.push_back(k2);
            indices.push_back(k2 + 1);
        }
    }
}