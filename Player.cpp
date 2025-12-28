#include "Player.h"
#include <Novice.h>

void Player::Initialize() {
	position_ = { 200.0f,200.0f };
}

//今回は何もしない
void Player::Update() {}

void Player::Draw() {
	Novice::DrawBox((int)position_.x, (int)position_.y, 100, 100, 0.0f, WHITE, kFillModeSolid);
}

void Player::MoveRight() {
	this->position_.x += this->speed_;
}

void Player::MoveLeft() {
	this->position_.x -= this->speed_;
}