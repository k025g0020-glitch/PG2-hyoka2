#include "Player.h"

Player::Player() {
    Init();
}

void Player::Init() {
    x_ = 640;
    y_ = 600;
    speed_ = 5;
    radius_ = 20;
    bullet_.isAlive = false;
    bullet_.x = 0;
    bullet_.y = 0;
    bullet_.radius = 8;
}

void Player::Update(char* keys, char* preKeys) {
    if (keys[DIK_A]) x_ -= speed_;
    if (keys[DIK_D]) x_ += speed_;
    if (keys[DIK_W]) y_ -= speed_;
    if (keys[DIK_S]) y_ += speed_;


    if (keys[DIK_SPACE] && !preKeys[DIK_SPACE] && !bullet_.isAlive) {
        bullet_.isAlive = true;
        bullet_.x = x_;
        bullet_.y = y_;
    }

    if (bullet_.isAlive) {
        bullet_.y -= 10;
        if (bullet_.y < -bullet_.radius) {
            bullet_.isAlive = false;
        }
    }
}

void Player::Draw() {
    if (bullet_.isAlive) {
        Novice::DrawEllipse(bullet_.x, bullet_.y, bullet_.radius, bullet_.radius, 0.0f, RED, kFillModeSolid);
    }
    Novice::DrawEllipse(x_, y_, radius_, radius_, 0.0f, WHITE, kFillModeSolid);
}