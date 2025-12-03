#include "house.h"

House::House() : x(-0.5f), y(0.0f), rotation(0.0f), scale(1.0f) {
    setupGeometry();
}

House::~House() {
    glDeleteVertexArrays(1, &roofVAO);
    glDeleteVertexArrays(1, &baseVAO);
    glDeleteBuffers(1, &roofVBO);
    glDeleteBuffers(1, &baseVBO);
}

void House::setupGeometry() {
    // Base rectangle vertices (dark brown)
    float baseVertices[] = {
        // Base rectangle (2 triangles)
        -0.4f, -0.5f, 0.0f,   // bottom left
         0.4f, -0.5f, 0.0f,   // bottom right
         0.4f,  0.0f, 0.0f,   // top right
        -0.4f, -0.5f, 0.0f,   // bottom left
         0.4f,  0.0f, 0.0f,   // top right
        -0.4f,  0.0f, 0.0f,   // top left
    };
    
    // Roof triangle vertices (light brown)
    float roofVertices[] = {
        // Roof triangle
        -0.5f,  0.0f, 0.0f,   // left corner
         0.5f,  0.0f, 0.0f,   // right corner
         0.0f,  0.4f, 0.0f    // top peak
    };

    // Setup base VAO/VBO
    glGenVertexArrays(1, &baseVAO);
    glGenBuffers(1, &baseVBO);
    glBindVertexArray(baseVAO);
    glBindBuffer(GL_ARRAY_BUFFER, baseVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(baseVertices), baseVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // Setup roof VAO/VBO
    glGenVertexArrays(1, &roofVAO);
    glGenBuffers(1, &roofVBO);
    glBindVertexArray(roofVAO);
    glBindBuffer(GL_ARRAY_BUFFER, roofVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(roofVertices), roofVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void House::render(unsigned int shaderProgram, int offsetLocation, int colorLocation, int rotationLocation, int scaleLocation) {
    // Set uniforms for position, rotation, scale
    glUniform2f(offsetLocation, x, y);
    glUniform1f(rotationLocation, rotation);
    glUniform1f(scaleLocation, scale);
    
    // Render base (dark brown)
    glUniform3f(colorLocation, 0.4f, 0.2f, 0.1f); // Dark brown
    glBindVertexArray(baseVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6); // 6 vertices for base rectangle
    
    // Render roof (light brown)
    glUniform3f(colorLocation, 0.8f, 0.5f, 0.3f); // Very light brown/beige
    glBindVertexArray(roofVAO);
    glDrawArrays(GL_TRIANGLES, 0, 3); // 3 vertices for roof triangle
}

void House::handleKeyboard(GLFWwindow* window, float moveSpeed) {
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        y += moveSpeed;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        y -= moveSpeed;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        x -= moveSpeed;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        x += moveSpeed;
    
    // Rotation controls
    if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS)
        rotation += 0.0005f;  // Slower clockwise rotation
    if (glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS)
        rotation -= 0.0005f;  // Slower counter-clockwise rotation
        
    // Scale controls
    if (glfwGetKey(window, GLFW_KEY_EQUAL) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_KP_ADD) == GLFW_PRESS)
        scale += 0.0005f;  // Expand (+ key)
    if (glfwGetKey(window, GLFW_KEY_MINUS) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_KP_SUBTRACT) == GLFW_PRESS)
        scale = std::max(0.1f, scale - 0.0005f);  // Shrink (- key, minimum 0.1)
}

bool House::isMouseOver(double mouseX, double mouseY, int windowWidth, int windowHeight) {
    // Convert mouse coordinates to OpenGL coordinates
    float glX = (float)(mouseX / windowWidth) * 2.0f - 1.0f;
    float glY = -((float)(mouseY / windowHeight) * 2.0f - 1.0f);
    
    // Simple bounding box check for triangle (approximate)
    return (glX >= x - 0.5f && glX <= x + 0.5f && 
            glY >= y - 0.5f && glY <= y + 0.5f);
}

void House::updatePosition(float deltaX, float deltaY) {
    x += deltaX;
    y += deltaY;
}