#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <shader.h>
#include <texture.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <camera.h>

float tri[] = {
    // Pos               // Colour
    -0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f,
     0.0f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f,
     0.5f, -0.5f,  0.0f,  0.0f,  0.0f,  1.0f
};

float rect[] = {
    // Pos               // UV
     1.0f,  1.0f,  0.0f,  1.0f,  1.0f,
     1.0f, -1.0f,  0.0f,  1.0f,  0.0f,
    -1.0f,  1.0f,  0.0f,  0.0f,  1.0f,
     
    -1.0f, -1.0f,  0.0f,  0.0f,  0.0f,
    -1.0f,  1.0f,  0.0f,  0.0f,  1.0f,
     1.0f, -1.0f,  0.0f,  1.0f,  0.0f
};

float cube[] = {
    // Pos                // UV       // Normals
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,  0.0f,  0.0f, -1.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 0.0f,  0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,  0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,  0.0f,  0.0f, -1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,  0.0f,  0.0f, -1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,  0.0f,  0.0f, -1.0f,

    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,  0.0f,  0.0f,  1.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,  0.0f,  0.0f,  1.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,  0.0f,  0.0f,  1.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,  0.0f,  0.0f,  1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,  0.0f,  0.0f,  1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,  0.0f,  0.0f,  1.0f,

    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f, -0.5f,  1.0f, 1.0f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, -1.0f,  0.0f,  0.0f,

     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 1.0f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 1.0f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,  1.0f,  0.0f,  0.0f,

    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 1.0f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,  0.0f, -1.0f,  0.0f,

    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,  0.0f,  1.0f,  0.0f
};

struct Material {
    int shine;    // Powers of 2, size of specular highlights
    float finish; // 0-1, how much specular highlights reflect the base texture or a white finish
    float spec_strength;    // 0-1, How bright the specular highlight is
};

struct Light {
    glm::vec3 pos;
    glm::vec3 colour;
    glm::vec3 ambient;
};

void processInput(GLFWwindow *window);
void setTexParams(GLenum wrap_s, GLenum wrap_t, GLenum min_filter, GLenum mag_filter);
void mouseCallback(GLFWwindow *window, double xpos, double ypos);

int scr_x = 800;
int scr_y = 600;
int fb_x = scr_x;
int fb_y = scr_y;
float t = 0.0f;
float dt;
Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
float cam_speed = 2.5f;
float cam_sens = 0.1f;
bool first_mouse = true;
float last_x = (float)scr_x/2.0f;
float last_y = (float)scr_y/2.0f;
Material metal {256, 0.0f, 0.8f};
Light lamp {
    glm::vec3(0.0f, 0.0f, 4.0f),
    glm::vec3(1.0f, 1.0f, 1.0f),
    glm::vec3(0.1f, 0.2f, 0.3f)
};

int main() {
    std::cout << "OpenGL Tutorial\n";
    
    // Init & Configure OpenGL
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    // Create Window
    GLFWwindow* window = glfwCreateWindow(scr_x, scr_y, "OpenGL Window", NULL, NULL);
    if (window == NULL) {
        std::cout << "Window creation failed.\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    
    // Init GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "GLAD initialisation failed.\n";
        return -1;
    }
    
    // Init Viewport
    glfwGetFramebufferSize(window, &fb_x, &fb_y);
    glViewport(0, 0, fb_x, fb_y);
    // std::cout << static_cast<float>(fb_x) / static_cast<float>(scr_x) << "\n";
    
    // GL Settings
    glEnable(GL_DEPTH_TEST);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, mouseCallback);
    
    // Create Shaders
    Shader testShader("src/shaders/testing/v.glsl", "src/shaders/testing/f.glsl");
    Shader lampShader("src/shaders/lamp/v.glsl", "src/shaders/lamp/f.glsl");
    
    // Create main VBO, VAO
    unsigned int mainVBO, mainVAO;
    glGenVertexArrays(1, &mainVAO);
    glGenBuffers(1, &mainVBO);
    glBindVertexArray(mainVAO);
    glBindBuffer(GL_ARRAY_BUFFER, mainVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cube), cube, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)(3*sizeof(float)));
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)(5*sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    
    unsigned int lampVAO;
    glGenVertexArrays(1, &lampVAO);
    glBindVertexArray(lampVAO);
    glBindBuffer(GL_ARRAY_BUFFER, mainVBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // Texture loading
    Texture tough("assets/tough.png", GL_RGB, true, true);
    Texture clock("assets/clock3.png", GL_RGBA, true, true);
    setTexParams(GL_REPEAT, GL_REPEAT, GL_LINEAR, GL_NEAREST);
    
    // Main Loop
    while (!glfwWindowShouldClose(window)) {
        dt = (float)glfwGetTime() - t;
        t = (float)glfwGetTime();
        processInput(window);
        
        glClearColor(lamp.ambient.x, lamp.ambient.y, lamp.ambient.z, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        // camera.pos = glm::vec3(0.0f, 0.0f, 1.5f*sin(t)+1.5f);
        lamp.pos = glm::vec3(0.0f, 0.0f, sin(t) + 2.1f);
        
        glm::mat4 model = glm::mat4(1.0f);
        // model = glm::rotate(model, std::sin((float)glfwGetTime()), glm::vec3(0.0f, 1.0f, 0.5f));
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 projection = glm::perspective(glm::radians(camera.fov), (float)scr_x/(float)scr_y, 0.1f, 1000.0f);
        
        testShader.use();
        glBindVertexArray(mainVAO);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, clock.ID);
        testShader.setMat4("model", model);
        testShader.setMat4("view", view);
        testShader.setMat4("proj", projection);
        testShader.setInt("tex", 0);
        testShader.setVec3("light_colour", lamp.colour);
        testShader.setVec3("light_pos", lamp.pos);
        testShader.setVec3("ambient", lamp.ambient);
        testShader.setVec3("view_pos", camera.pos);
        testShader.setInt("shine", metal.shine);
        testShader.setFloat("finish", metal.finish);
        testShader.setFloat("spec_strength", metal.spec_strength);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        
        model = glm::translate(glm::mat4(1.0f), lamp.pos);
        model = glm::scale(model, glm::vec3(0.2f));
        
        lampShader.use();
        glBindVertexArray(lampVAO);
        lampShader.setMat4("model", model);
        lampShader.setMat4("view", view);
        lampShader.setMat4("proj", projection);
        lampShader.setVec3("light_colour", lamp.colour);
        lampShader.setVec3("ambient", lamp.ambient);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    // Exit Properly
    testShader.del();
    glfwTerminate();
    return 0;
};

void processInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        camera.pos += dt * cam_speed * camera.front;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        camera.pos -= dt * cam_speed * camera.front;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        camera.pos += dt * cam_speed * camera.right;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        camera.pos -= dt * cam_speed * camera.right;
    }
};

void mouseCallback(GLFWwindow *window, double x_pos, double y_pos) {
    if (first_mouse) {
        last_x = x_pos;
        last_y = y_pos;
        first_mouse = false;
    }
    float x_offset = (x_pos - last_x) * cam_sens;
    float y_offset = (last_y - y_pos) * cam_sens;
    last_x = x_pos;
    last_y = y_pos;
    
    camera.yaw += x_offset;
    camera.pitch += y_offset;
    if (camera.pitch > 89.0f) camera.pitch = 89.0f;
    if (camera.pitch < -89.0f) camera.pitch = -89.0f;
    camera.updateVectors();
};

void setTexParams(GLenum wrap_s=GL_REPEAT, GLenum wrap_t=GL_REPEAT, GLenum min_filter=GL_LINEAR, GLenum mag_filter=GL_NEAREST) {
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap_s);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap_t);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, min_filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, mag_filter);
};
