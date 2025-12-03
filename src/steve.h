#pragma once
#include "config.h"

class Steve {
public:
    Steve();
    ~Steve();
    
    void render(unsigned int shaderProgram, int offsetLocation, int colorLocation, int rotationLocation, int scaleLocation);
    void handleKeyboard(GLFWwindow* window, float moveSpeed);
    bool isMouseOver(double mouseX, double mouseY, int windowWidth, int windowHeight);
    void updatePosition(float deltaX, float deltaY);
    
    float getX() const { return x; }
    float getY() const { return y; }
    float getRotation() const { return rotation; }
    float getScale() const { return scale; }

private:
    float x, y;
    float rotation;  // Angle in radians
    float scale;     // Scale factor
    unsigned int skinVAO, skinVBO;    // Head and arms (skin color)
    unsigned int bodyVAO, bodyVBO;    // Body (blue)
    unsigned int legsVAO, legsVBO;    // Legs (brown)
    void setupGeometry();
};