#include <Novice.h>
#include "Player.h"
#include "Enemy.h"
#include <math.h>

#ifdef USE_IMGUI
#include <imgui.h>
#endif

enum Scene {
	TITLE,
	GAME
};

const char kWindowTitle[] = "LC1C_14_タキエ_コウガ_PG2_hyoka2";

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	Player* player = new Player();
	Enemy* enemy = new Enemy();

	Scene scene = TITLE;

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		switch (scene) {
		case TITLE:
			if (keys[DIK_SPACE] && !preKeys[DIK_SPACE]) {
				player->Init();
				enemy->Init();
				scene = GAME;
			}

			Novice::ScreenPrintf(600, 360, "TITLE");
			Novice::ScreenPrintf(560, 400, "Press SPACE to START");
			break;

		case GAME:
			player->Update(keys, preKeys);
			enemy->Update();

			// 当たり判定
			Bullet& b = player->GetBullet();
			if (b.isAlive) {
				float dx = (float)(b.x - enemy->GetX());
				float dy = (float)(b.y - enemy->GetY());
				float distance = sqrtf(dx * dx + dy * dy);
				if (distance <= (float)(b.radius + enemy->GetRadius())) {
					enemy->Respawn();
					b.isAlive = false;
				}
			}

			// 当たり判定
			float p_dx = (float)(player->GetX() - enemy->GetX());
			float p_dy = (float)(player->GetY() - enemy->GetY());
			float p_distance = sqrtf(p_dx * p_dx + p_dy * p_dy);
			if (p_distance <= (float)(player->GetRadius() + enemy->GetRadius())) {
				scene = TITLE;
			}
		}

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		player->Draw();
		enemy->Draw();

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	delete player;
	delete enemy;

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
