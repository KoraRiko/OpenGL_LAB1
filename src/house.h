#pragma once
#include "config.h"

class House {
public:
    House();
    ~House();
    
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
    unsigned int roofVAO, roofVBO;    // For roof (light brown)
    unsigned int baseVAO, baseVBO;    // For base (dark brown)
    void setupGeometry();
};