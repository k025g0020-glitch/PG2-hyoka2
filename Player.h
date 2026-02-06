#pragma once
#include <Novice.h>

struct Bullet {
    int x, y;
    int radius;
    bool isAlive;
};

class Player {
public:
    Player();
    void Init();
    void Update(char* keys, char* preKeys);
    void Draw();

    int GetX() { return x_; }
    int GetY() { return y_; }
    int GetRadius() { return radius_; }
    Bullet& GetBullet() { return bullet_; }

private:
    int x_, y_;
    int speed_;
    int radius_;
    Bullet bullet_;
};