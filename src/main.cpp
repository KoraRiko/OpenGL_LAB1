#include "config.h"
#include "house.h"
#include "steve.h"

// Vertex shader source code
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
uniform vec2 uOffset;
uniform float uRotation;
uniform float uScale;
void main()
{
   float cosA = cos(uRotation);
   float sinA = sin(uRotation);
   
   // Apply scale first
   float scaledX = aPos.x * uScale;
   float scaledY = aPos.y * uScale;
   
   // Apply rotation matrix
   float rotatedX = scaledX * cosA - scaledY * sinA;
   float rotatedY = scaledX * sinA + scaledY * cosA;
   
   gl_Position = vec4(rotatedX + uOffset.x, rotatedY + uOffset.y, aPos.z, 1.0);
}
)";

// Fragment shader source code  
const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;
uniform vec3 uColor;
void main()
{
   FragColor = vec4(uColor, 1.0f);
}
)";

// Global variables for mouse handling
bool isDragging = false;
double lastMouseX, lastMouseY;

// Which object is being dragged
enum DragTarget { NONE, HOUSE_TARGET, STEVE_TARGET };
DragTarget currentDragTarget = NONE;

// Global object pointers (will be initialized after OpenGL setup)
House* house = nullptr;
Steve* steve = nullptr;

// Background variables
unsigned int topVAO, topVBO, bottomVAO, bottomVBO;
void setupBackground() {
    // Top half (light blue)
    float topVertices[] = {
        -1.0f,  0.0f, 0.0f,  // bottom left
         1.0f,  0.0f, 0.0f,  // bottom right
         1.0f,  1.0f, 0.0f,  // top right
        -1.0f,  0.0f, 0.0f,  // bottom left
         1.0f,  1.0f, 0.0f,  // top right
        -1.0f,  1.0f, 0.0f   // top left
    };
    
    // Bottom half (green)
    float bottomVertices[] = {
        -1.0f, -1.0f, 0.0f,  // bottom left
         1.0f, -1.0f, 0.0f,  // bottom right
         1.0f,  0.0f, 0.0f,  // top right
        -1.0f, -1.0f, 0.0f,  // bottom left
         1.0f,  0.0f, 0.0f,  // top right
        -1.0f,  0.0f, 0.0f   // top left
    };
    
    // Setup top VAO/VBO
    glGenVertexArrays(1, &topVAO);
    glGenBuffers(1, &topVBO);
    glBindVertexArray(topVAO);
    glBindBuffer(GL_ARRAY_BUFFER, topVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(topVertices), topVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // Setup bottom VAO/VBO
    glGenVertexArrays(1, &bottomVAO);
    glGenBuffers(1, &bottomVBO);
    glBindVertexArray(bottomVAO);
    glBindBuffer(GL_ARRAY_BUFFER, bottomVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(bottomVertices), bottomVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

// Mouse button callback
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            double mouseX, mouseY;
            glfwGetCursorPos(window, &mouseX, &mouseY);
            
            int width, height;
            glfwGetWindowSize(window, &width, &height);
            
            // Check which object is under the cursor (steve has priority)
            if (steve && steve->isMouseOver(mouseX, mouseY, width, height)) {
                currentDragTarget = STEVE_TARGET;
                isDragging = true;
                lastMouseX = mouseX;
                lastMouseY = mouseY;
            } else if (house && house->isMouseOver(mouseX, mouseY, width, height)) {
                currentDragTarget = HOUSE_TARGET;
                isDragging = true;
                lastMouseX = mouseX;
                lastMouseY = mouseY;
            }
        } else if (action == GLFW_RELEASE) {
            isDragging = false;
            currentDragTarget = NONE;
        }
    }
}

// Mouse movement callback
void cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
    if (isDragging && currentDragTarget != NONE) {
        // Calculate mouse movement delta
        double deltaX = xpos - lastMouseX;
        double deltaY = ypos - lastMouseY;
        
        // Convert screen coordinates to OpenGL coordinates
        int width, height;
        glfwGetWindowSize(window, &width, &height);
        
        // Scale movement to OpenGL coordinate system
        float moveX = (float)(deltaX / width) * 2.0f;
        float moveY = -(float)(deltaY / height) * 2.0f; // Invert Y axis
        
        // Apply movement to the correct object
        if (currentDragTarget == HOUSE_TARGET && house) {
            house->updatePosition(moveX, moveY);
        } else if (currentDragTarget == STEVE_TARGET && steve) {
            steve->updatePosition(moveX, moveY);
        }
        
        // Update last mouse position
        lastMouseX = xpos;
        lastMouseY = ypos;
    }
}

int main() {
    GLFWwindow* window;
    if (!glfwInit()) {
        std::cerr << "Could not start GLFW" << std::endl;
        return -1;
    }

    // Set OpenGL version
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(800, 600, "House and Steve", NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Set mouse callbacks
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);

    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwTerminate();
        return -1;
    }

    // Create and compile vertex shader
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    // Create and compile fragment shader
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    // Create shader program
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    // Delete shaders (no longer needed)
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // Get uniform locations
    int offsetLocation = glGetUniformLocation(shaderProgram, "uOffset");
    int colorLocation = glGetUniformLocation(shaderProgram, "uColor");
    int rotationLocation = glGetUniformLocation(shaderProgram, "uRotation");
    int scaleLocation = glGetUniformLocation(shaderProgram, "uScale");

    // Create objects after OpenGL initialization
    house = new House();
    steve = new Steve();
    
    // Setup background
    setupBackground();

    // Variables for movement
    float moveSpeed = 0.0005f;

    std::cout << "Purple house and blue Steve created!" << std::endl;
    std::cout << "House: arrow keys or mouse | Steve: WASD or mouse | ESC to exit" << std::endl;
    std::cout << "House rotation: C (clockwise) | V (counter-clockwise)" << std::endl;
    std::cout << "House scale: + (expand) | - (shrink)" << std::endl;
    std::cout << "Steve rotation: Q (clockwise) | E (counter-clockwise)" << std::endl;
    std::cout << "Steve scale: Z (expand) | X (shrink)" << std::endl;
    std::cout << "Click and drag objects to move them with mouse!" << std::endl;

    // Render loop
    while (!glfwWindowShouldClose(window))
    {
        // Handle input
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);
        
        // Handle keyboard input for objects
        if (house) house->handleKeyboard(window, moveSpeed);
        if (steve) steve->handleKeyboard(window, moveSpeed);

        // Render
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);
        
        // Render top half (light blue)
        glUniform3f(colorLocation, 0.6f, 0.9f, 1.0f); // Light blue
        glUniform2f(offsetLocation, 0.0f, 0.0f);
        glUniform1f(rotationLocation, 0.0f);
        glUniform1f(scaleLocation, 1.0f);
        glBindVertexArray(topVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        
        // Render bottom half (green)
        glUniform3f(colorLocation, 0.2f, 0.7f, 0.2f); // Green
        glBindVertexArray(bottomVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // Render objects
        if (house) house->render(shaderProgram, offsetLocation, colorLocation, rotationLocation, scaleLocation);
        if (steve) steve->render(shaderProgram, offsetLocation, colorLocation, rotationLocation, scaleLocation);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup
    delete house;
    delete steve;
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}