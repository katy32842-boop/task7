#define GLFW_DLL
#define GLEW_DLL

#include <iostream>
#include <cmath>

#include "GL/glew.h"
#include "GLFW/glfw3.h"
#include "Shader.h"
#include "Model.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "task1.h"

glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 5.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

float cameraSpeed = 0.005f;
float yaw = -90.0f;
float pitch = 0.0f;
float lastX = 512.0f, lastY = 512.0f;
bool  firstMouse = true;


float mesh1OffsetZ = 0.0f;
const float MESH1_MIN_Z = -0.7f;
const float MESH1_MAX_Z = 1.5f;

float mesh2Angle = 0.0f;
const float MESH2_MIN_ANGLE = glm::radians(-45.0f);
const float MESH2_MAX_ANGLE = glm::radians(45.0f);

float mesh3Angle = 0.0f;
const float MESH3_MIN_ANGLE = glm::radians(-90.0f);
const float MESH3_MAX_ANGLE = glm::radians(90.0f);

const glm::vec3 MESH1_pivot = glm::vec3(-0.0585f, 0.9240f, 0.1736f);
const glm::vec3 MESH2_pivot = glm::vec3(-0.2315f, 1.9464f, 0.0521f);
const glm::vec3 MESH3_pivot = glm::vec3(-1.8388f, 1.9399f, 0.0516f);

float deltaTime = 0.0f;
float lastFrame = 0.0f;

void processInput(GLFWwindow* window)
{
    // Камера
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
    {
        float newVal = mesh1OffsetZ + deltaTime * 1.0f;
        if (newVal > MESH1_MAX_Z) newVal = MESH1_MAX_Z;  
        mesh1OffsetZ = newVal;
    }
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS)
    {
        float newVal = mesh1OffsetZ - deltaTime * 1.0f;
        if (newVal < MESH1_MIN_Z) newVal = MESH1_MIN_Z;  
        mesh1OffsetZ = newVal;
    }

    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        mesh2Angle = glm::clamp(mesh2Angle + deltaTime * glm::radians(60.0f), MESH2_MIN_ANGLE, MESH2_MAX_ANGLE);
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        mesh2Angle = glm::clamp(mesh2Angle - deltaTime * glm::radians(60.0f), MESH2_MIN_ANGLE, MESH2_MAX_ANGLE);

    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
        mesh3Angle = glm::clamp(mesh3Angle + deltaTime * glm::radians(60.0f), MESH3_MIN_ANGLE, MESH3_MAX_ANGLE);
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
        mesh3Angle = glm::clamp(mesh3Angle - deltaTime * glm::radians(60.0f), MESH3_MIN_ANGLE, MESH3_MAX_ANGLE);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse) {
        lastX = (float)xpos;
        lastY = (float)ypos;
        firstMouse = false;
    }
    float xoffset = (float)xpos - lastX;
    float yoffset = lastY - (float)ypos;
    lastX = (float)xpos;
    lastY = (float)ypos;

    xoffset *= 0.02f;
    yoffset *= 0.02f;
    yaw += xoffset;
    pitch += yoffset;
    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);
}

void drawMesh(Shader& shader, Mesh& mesh,
    const glm::mat4& model,
    const glm::mat4& view,
    const glm::mat4& projection,
    const glm::vec3& lightPos,
    const glm::vec3& camPos)
{
    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));

    shader.setMat4("model", model);
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);
    shader.setMat3("normalMatrix", normalMatrix);

    shader.setVec3("material.ambient", 0.30f, 0.12f, 0.08f);
    shader.setVec3("material.diffuse", 0.90f, 0.45f, 0.25f);
    shader.setVec3("material.specular", 1.00f, 0.75f, 0.55f);
    shader.setFloat("material.shininess", 96.0f);

    shader.setVec3("light.position", lightPos.x, lightPos.y, lightPos.z);
    shader.setVec3("light.ambient", 0.2f, 0.2f, 0.2f);
    shader.setVec3("light.diffuse", 0.8f, 0.8f, 0.8f);
    shader.setVec3("light.specular", 1.0f, 1.0f, 1.0f);

    shader.setVec3("viewPos", camPos.x, camPos.y, camPos.z);

    mesh.Draw();
}


int main()
{
    if (!glfwInit()) return 1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    GLFWwindow* Window = glfwCreateWindow(600, 600, "Lab_7", NULL, NULL);
    glfwMakeContextCurrent(Window);

    glewExperimental = GL_TRUE;
    glewInit();

    glfwSetCursorPosCallback(Window, mouse_callback);
    glfwSetInputMode(Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glEnable(GL_DEPTH_TEST);

    Shader lightShader("triangle.vert", "triangle.frag");
    Model  ourModel("Lab_5.obj");

    glm::vec3 lightPos(2.0f, 3.0f, 4.0f);

    std::cout << "=== Управление ===" << std::endl;
    std::cout << "W/A/S/D  — камера" << std::endl;
    std::cout << "Z / X    — Mesh1 вверх/вниз по Z (лимит +-1.5)" << std::endl;
    std::cout << "Q / E    — Mesh2 вращение по Z +/-" << std::endl;
    std::cout << "R / F    — Mesh3 вращение по Z +/-" << std::endl;

    while (!glfwWindowShouldClose(Window))
    {
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(Window);

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        lightShader.use();

        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1.0f, 0.1f, 100.0f);


        glm::mat4 model0 = glm::mat4(1.0f);
        drawMesh(lightShader, ourModel.meshes[0], model0, view, projection, lightPos, cameraPos);


        glm::mat4 model1 = model0 *
            glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, mesh1OffsetZ));
        drawMesh(lightShader, ourModel.meshes[1], model1, view, projection, lightPos, cameraPos);


        glm::mat4 model2 = model1 *
            glm::translate(glm::mat4(1.0f), MESH2_pivot) *
            glm::rotate(glm::mat4(1.0f), mesh2Angle, glm::vec3(0.0f, 0.0f, 1.0f)) *
            glm::translate(glm::mat4(1.0f), -MESH2_pivot);
        drawMesh(lightShader, ourModel.meshes[2], model2, view, projection, lightPos, cameraPos);


        glm::mat4 model3 = model2 *
            glm::translate(glm::mat4(1.0f), MESH3_pivot) *
            glm::rotate(glm::mat4(1.0f), mesh3Angle, glm::vec3(0.0f, 0.0f, 1.0f)) *
            glm::translate(glm::mat4(1.0f), -MESH3_pivot);
        drawMesh(lightShader, ourModel.meshes[3], model3, view, projection, lightPos, cameraPos);

        glfwSwapBuffers(Window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
