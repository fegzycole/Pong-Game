#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

class Renderer;

class GameObject {
protected:
    float x, y;              // Position
    float width, height;     // Dimensions
    float velocityX, velocityY;  // Velocity

public:
    GameObject(float x, float y, float width, float height);
    virtual ~GameObject() = default;
 
    virtual void update(float deltaTime) = 0;
    virtual void render(Renderer& renderer) const = 0;

    // Getters
    float getX() const { return x; }
    float getY() const { return y; }
    float getWidth() const { return width; }
    float getHeight() const { return height; }
    float getVelocityX() const { return velocityX; }
    float getVelocityY() const { return velocityY; }

    // Setters
    void setX(float newX) { x = newX; }
    void setY(float newY) { y = newY; }
    void setVelocityX(float vx) { velocityX = vx; }
    void setVelocityY(float vy) { velocityY = vy; }
};

#endif // GAMEOBJECT_H
