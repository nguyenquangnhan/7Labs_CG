#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <sstream>
#include "mesh.h"

using namespace std;
using namespace glm;

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

float cameraDistance = 3.0f;
quat cameraRotation = quat(1.0f, 0.0f, 0.0f, 0.0f);

vec3 lightPos(1.5f, 1.0f, 1.5f);
float lightYaw = 45.0f;
float lightPitch = 35.0f;

bool isDraggingLight = false;
double lastX = 0, lastY = 0;
bool firstMouse = true;

int currentWidth = SCR_WIDTH;
int currentHeight = SCR_HEIGHT;

const float ROTATION_SPEED = 120.0f;
int currentModel = 0; // 0 = Sphere, 1 = Cube, 2 = Torus

string readFile(const string& path) {
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Failed to open file: " << path << endl;
        return "";
    }
    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

void checkCompileErrors(unsigned int shader, const string& type) {
    int success;
    char infoLog[1024];
    if (type != "PROGRAM") {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
            cerr << "SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << endl;
        }
    } else {
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(shader, 1024, nullptr, infoLog);
            cerr << "PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << endl;
        }
    }
}

unsigned int createShaderProgram(const string& vertexPath, const string& fragmentPath) {
    string vCode = readFile(vertexPath);
    string fCode = readFile(fragmentPath);

    if (vCode.empty() || fCode.empty()) return 0;

    const char* vShaderCode = vCode.c_str();
    const char* fShaderCode = fCode.c_str();

    unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vShaderCode, nullptr);
    glCompileShader(vertex);
    checkCompileErrors(vertex, "VERTEX");

    unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fShaderCode, nullptr);
    glCompileShader(fragment);
    checkCompileErrors(fragment, "FRAGMENT");

    unsigned int program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    checkCompileErrors(program, "PROGRAM");

    glDeleteShader(vertex);
    glDeleteShader(fragment);
    return program;
}

void framebuffer_size_callback(GLFWwindow*, int width, int height) {
    currentWidth = width;
    currentHeight = height;
    glViewport(0, 0, width, height);
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS) {
            isDraggingLight = true;
            glfwGetCursorPos(window, &lastX, &lastY);
            firstMouse = true;
        }
    } else if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
        isDraggingLight = false;
}

void mouse_callback(GLFWwindow*, double xpos, double ypos) {
    if (!isDraggingLight) return;
    if (firstMouse) { lastX = xpos; lastY = ypos; firstMouse = false; return; }
    float xoffset = (xpos - lastX) * 0.3f;
    float yoffset = (lastY - ypos) * 0.3f;
    lastX = xpos; lastY = ypos;
    lightYaw += xoffset;
    lightPitch = clamp(lightPitch + yoffset, -89.0f, 89.0f);
}

void scroll_callback(GLFWwindow*, double, double yoffset) {
    cameraDistance -= (float)yoffset * 0.2f;
    cameraDistance = clamp(cameraDistance, 1.0f, 10.0f);
}

int main() {
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Phong Shading - Sphere & Cube Toggle", nullptr, nullptr);
    if (!window) { glfwTerminate(); return -1; }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        cerr << "Failed to initialize GLAD" << endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    unsigned int shaderProgram = createShaderProgram("shaders/phong.vert", "shaders/phong.frag");
    if (!shaderProgram) return -1;

    vector<float> verticesSphere, verticesCube, verticesTorus;;
    vector<unsigned int> indicesSphere, indicesCube, indicesTorus;

    createSphere(verticesSphere, indicesSphere);
    createCube(verticesCube, indicesCube);
    createTorus(verticesTorus, indicesTorus);

    unsigned int VAO_sphere, VBO_sphere, EBO_sphere;
    glGenVertexArrays(1, &VAO_sphere);
    glGenBuffers(1, &VBO_sphere);
    glGenBuffers(1, &EBO_sphere);
    glBindVertexArray(VAO_sphere);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_sphere);
    glBufferData(GL_ARRAY_BUFFER, verticesSphere.size()*sizeof(float), verticesSphere.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_sphere);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicesSphere.size()*sizeof(unsigned int), indicesSphere.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);

    unsigned int VAO_cube, VBO_cube, EBO_cube;
    glGenVertexArrays(1, &VAO_cube);
    glGenBuffers(1, &VBO_cube);
    glGenBuffers(1, &EBO_cube);
    glBindVertexArray(VAO_cube);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_cube);
    glBufferData(GL_ARRAY_BUFFER, verticesCube.size()*sizeof(float), verticesCube.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_cube);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicesCube.size()*sizeof(unsigned int), indicesCube.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);

    unsigned int VAO_torus, VBO_torus, EBO_torus;
    glGenVertexArrays(1, &VAO_torus);
    glGenBuffers(1, &VBO_torus);
    glGenBuffers(1, &EBO_torus);
    glBindVertexArray(VAO_torus);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_torus);
    glBufferData(GL_ARRAY_BUFFER, verticesTorus.size() * sizeof(float), verticesTorus.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_torus);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicesTorus.size() * sizeof(unsigned int), indicesTorus.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    float deltaTime = 0.0f, lastFrame = 0.0f;

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        static bool tPressed = false;
        if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS && !tPressed) {
            currentModel = (currentModel + 1) % 3;
            tPressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_T) == GLFW_RELEASE) tPressed = false;

        float rotSpeed = radians(ROTATION_SPEED) * deltaTime;
        quat rotX = angleAxis(0.0f, vec3(1,0,0));
        quat rotY = angleAxis(0.0f, vec3(0,1,0));

        if (glfwGetKey(window, GLFW_KEY_W)==GLFW_PRESS) rotX = angleAxis( rotSpeed, vec3(1,0,0));
        if (glfwGetKey(window, GLFW_KEY_S)==GLFW_PRESS) rotX = angleAxis(-rotSpeed, vec3(1,0,0));
        if (glfwGetKey(window, GLFW_KEY_A)==GLFW_PRESS) rotY = angleAxis( rotSpeed, vec3(0,1,0));
        if (glfwGetKey(window, GLFW_KEY_D)==GLFW_PRESS) rotY = angleAxis(-rotSpeed, vec3(0,1,0));

        cameraRotation = normalize(rotY * cameraRotation * rotX);

        vec3 forward = cameraRotation * vec3(0,0,-1);
        vec3 cameraPos = forward * cameraDistance;

        float lightRadius = 2.0f;
        lightPos.x = lightRadius * cos(radians(lightPitch)) * cos(radians(lightYaw));
        lightPos.y = lightRadius * sin(radians(lightPitch));
        lightPos.z = lightRadius * cos(radians(lightPitch)) * sin(radians(lightYaw));

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glUseProgram(shaderProgram);

        mat4 model = mat4(1.0f);

        mat4 view = lookAt(cameraPos, vec3(0.0f), cameraRotation * vec3(0,1,0));
        float aspect = (float)currentWidth / currentHeight;
        mat4 projection = perspective(radians(45.0f), aspect, 0.1f, 100.0f);

        glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"model"),1,GL_FALSE,value_ptr(model));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"view"),1,GL_FALSE,value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"projection"),1,GL_FALSE,value_ptr(projection));

        glUniform3fv(glGetUniformLocation(shaderProgram,"lightPos"),1,value_ptr(lightPos));
        glUniform3fv(glGetUniformLocation(shaderProgram,"viewPos"),1,value_ptr(cameraPos));
        glUniform3f(glGetUniformLocation(shaderProgram,"lightColor"),1.0f,1.0f,1.0f);

        if (currentModel == 0) // Vẽ Sphere
        {
            glUniform3f(glGetUniformLocation(shaderProgram,"objectColor"),0.3f,0.6f,1.0f); // Màu xanh
            glBindVertexArray(VAO_sphere);
            glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indicesSphere.size()), GL_UNSIGNED_INT, 0);
        }
        else if (currentModel == 1) // Vẽ Cube
        {
            glUniform3f(glGetUniformLocation(shaderProgram,"objectColor"),0.0f,1.0f,0.3f); // Màu xanh lá
            glBindVertexArray(VAO_cube);
            glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indicesCube.size()), GL_UNSIGNED_INT, 0);
        }
        else // (currentModel == 2) Vẽ Torus
        {
            glUniform3f(glGetUniformLocation(shaderProgram,"objectColor"),1.0f,0.5f,0.31f); // Màu cam
            glBindVertexArray(VAO_torus);
            glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indicesTorus.size()), GL_UNSIGNED_INT, 0);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO_sphere);
    glDeleteBuffers(1, &VBO_sphere);
    glDeleteBuffers(1, &EBO_sphere);
    glDeleteVertexArrays(1, &VAO_cube);
    glDeleteBuffers(1, &VBO_cube);
    glDeleteBuffers(1, &EBO_cube);
    glDeleteVertexArrays(1, &VAO_torus);
    glDeleteBuffers(1, &VBO_torus);
    glDeleteBuffers(1, &EBO_torus);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}


