#pragma once

#include <vector>
#include <cmath>

using namespace std;

void createSphere(vector<float>& vertices,
                  vector<unsigned int>& indices,
                  unsigned int sectorCount = 64,
                  unsigned int stackCount = 64);

void createCube(vector<float>& vertices,
                vector<unsigned int>& indices);

void createTorus(vector<float>& vertices,
                 vector<unsigned int>& indices,
                 float mainRadius = 1.0f,     // Bán kính vòng lớn
                 float tubeRadius = 0.4f,     // Bán kính vòng nhỏ (độ dày)
                 unsigned int mainSegments = 64, // Số "múi" của vòng lớn
                 unsigned int tubeSegments = 32); // Số "lát" của vòng nhỏ