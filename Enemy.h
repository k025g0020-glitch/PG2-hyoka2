#pragma once
#include <Novice.h>

class Enemy {
public:
    Enemy();
    void Init();
    void Update();
    void Draw();
    void Respawn();

    int GetX() { return x_; }
    int GetY() { return y_; }
    int GetRadius() { return radius_; }

private:
    int x_, y_;
    int speed_;
    int radius_;
};