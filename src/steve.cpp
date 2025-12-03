#include "steve.h"

Steve::Steve() : x(0.5f), y(0.0f), rotation(0.0f), scale(1.0f) {
    setupGeometry();
}

Steve::~Steve() {
    glDeleteVertexArrays(1, &skinVAO);
    glDeleteVertexArrays(1, &bodyVAO);
    glDeleteVertexArrays(1, &legsVAO);
    glDeleteBuffers(1, &skinVBO);
    glDeleteBuffers(1, &bodyVBO);
    glDeleteBuffers(1, &legsVBO);
}

void Steve::setupGeometry() {
    const float thickness = 0.1f;
    
    // Skin part vertices (head and arms) - will be flesh color
    float skinVertices[] = {
        // Head (octagon)
        0.0f, 0.3f, 0.0f,     0.0f, 0.4f, 0.0f,     0.07f, 0.39f, 0.0f,
        0.0f, 0.3f, 0.0f,     0.07f, 0.39f, 0.0f,   0.1f, 0.3f, 0.0f,
        0.0f, 0.3f, 0.0f,     0.1f, 0.3f, 0.0f,     0.07f, 0.21f, 0.0f,
        0.0f, 0.3f, 0.0f,     0.07f, 0.21f, 0.0f,   0.0f, 0.2f, 0.0f,
        0.0f, 0.3f, 0.0f,     0.0f, 0.2f, 0.0f,     -0.07f, 0.21f, 0.0f,
        0.0f, 0.3f, 0.0f,     -0.07f, 0.21f, 0.0f,  -0.1f, 0.3f, 0.0f,
        0.0f, 0.3f, 0.0f,     -0.1f, 0.3f, 0.0f,    -0.07f, 0.39f, 0.0f,
        0.0f, 0.3f, 0.0f,     -0.07f, 0.39f, 0.0f,  0.0f, 0.4f, 0.0f,
        
        // Left arm
        -0.2f,  0.1f-thickness, 0.0f,   0.0f,  0.1f-thickness, 0.0f,   0.0f,  0.1f+thickness, 0.0f,
        -0.2f,  0.1f-thickness, 0.0f,   0.0f,  0.1f+thickness, 0.0f,   -0.2f,  0.1f+thickness, 0.0f,
        
        // Right arm
         0.0f,  0.1f-thickness, 0.0f,   0.2f,  0.1f-thickness, 0.0f,   0.2f,  0.1f+thickness, 0.0f,
         0.0f,  0.1f-thickness, 0.0f,   0.2f,  0.1f+thickness, 0.0f,   0.0f,  0.1f+thickness, 0.0f
    };
    
    // Body vertices - will be blue
    float bodyVertices[] = {
        // Body
        -thickness,  0.2f, 0.0f,   thickness,  0.2f, 0.0f,   thickness, -0.1f, 0.0f,
        -thickness,  0.2f, 0.0f,   thickness, -0.1f, 0.0f,   -thickness, -0.1f, 0.0f
    };
    
    // Legs vertices - will be brown
    float legsVertices[] = {
        // Left leg
        -thickness, -0.1f, 0.0f,   thickness, -0.1f, 0.0f,   -0.1f, -0.4f, 0.0f,
        -thickness, -0.1f, 0.0f,   -0.1f, -0.4f, 0.0f,       -0.1f+thickness, -0.4f, 0.0f,
        
        // Right leg
        -thickness, -0.1f, 0.0f,   thickness, -0.1f, 0.0f,   0.1f, -0.4f, 0.0f,
        -thickness, -0.1f, 0.0f,   0.1f, -0.4f, 0.0f,        0.1f-thickness, -0.4f, 0.0f
    };
    
    // Setup skin part VAO/VBO
    glGenVertexArrays(1, &skinVAO);
    glGenBuffers(1, &skinVBO);
    glBindVertexArray(skinVAO);
    glBindBuffer(GL_ARRAY_BUFFER, skinVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skinVertices), skinVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // Setup body part VAO/VBO
    glGenVertexArrays(1, &bodyVAO);
    glGenBuffers(1, &bodyVBO);
    glBindVertexArray(bodyVAO);
    glBindBuffer(GL_ARRAY_BUFFER, bodyVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(bodyVertices), bodyVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // Setup legs part VAO/VBO
    glGenVertexArrays(1, &legsVAO);
    glGenBuffers(1, &legsVBO);
    glBindVertexArray(legsVAO);
    glBindBuffer(GL_ARRAY_BUFFER, legsVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(legsVertices), legsVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Steve::render(unsigned int shaderProgram, int offsetLocation, int colorLocation, int rotationLocation, int scaleLocation) {
    // Set uniforms for position, rotation, scale
    glUniform2f(offsetLocation, x, y);
    glUniform1f(rotationLocation, rotation);
    glUniform1f(scaleLocation, scale);
    
    // Render skin parts (flesh color)
    glUniform3f(colorLocation, 1.0f, 0.8f, 0.6f); // Flesh color
    glBindVertexArray(skinVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36); // 36 vertices for head and arms
    
    // Render body (blue)
    glUniform3f(colorLocation, 0.0f, 0.7f, 1.0f); // Light blue
    glBindVertexArray(bodyVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6); // 6 vertices for body
    
    // Render legs (brown)
    glUniform3f(colorLocation, 0.6f, 0.3f, 0.1f); // Brown color
    glBindVertexArray(legsVAO);
    glDrawArrays(GL_TRIANGLES, 0, 12); // 12 vertices for legs
}

void Steve::handleKeyboard(GLFWwindow* window, float moveSpeed) {
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        y += moveSpeed;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        y -= moveSpeed;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        x -= moveSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        x += moveSpeed;
        
    // Rotation controls
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        rotation += 0.0005f;  // Clockwise rotation
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        rotation -= 0.0005f;  // Counter-clockwise rotation
        
    // Scale controls
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
        scale += 0.0005f;  // Expand
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS)
        scale = std::max(0.1f, scale - 0.0005f);  // Shrink (minimum 0.1)
}

bool Steve::isMouseOver(double mouseX, double mouseY, int windowWidth, int windowHeight) {
    // Convert mouse coordinates to OpenGL coordinates
    float glX = (float)(mouseX / windowWidth) * 2.0f - 1.0f;
    float glY = -((float)(mouseY / windowHeight) * 2.0f - 1.0f);
    
    // Check if mouse is within square bounds
    return (glX >= x - 0.3f && glX <= x + 0.3f && 
            glY >= y - 0.3f && glY <= y + 0.3f);
}

void Steve::updatePosition(float deltaX, float deltaY) {
    x += deltaX;
    y += deltaY;
}