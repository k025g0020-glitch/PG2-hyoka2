#include "Enemy.h"
#include <stdlib.h>
#include <time.h>

Enemy::Enemy() {
    srand((unsigned int)time(NULL));
    Init();
}

void Enemy::Init() {
    x_ = 100;
    y_ = 100;
    speed_ = 4;
    radius_ = 15;
}

void Enemy::Update() {
    x_ += speed_;
    if (x_ - radius_ <= 0 || x_ + radius_ >= 1280) {
        speed_ *= -1;
    }
}

void Enemy::Respawn() {
    x_ = 100;
    y_ = 100;
}

void Enemy::Draw() {
    Novice::DrawEllipse(x_, y_, radius_, radius_, 0.0f, BLUE, kFillModeSolid);
}