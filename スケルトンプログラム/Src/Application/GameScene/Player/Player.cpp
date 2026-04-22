#include "Player.h"
#include <Windows.h>

void Player::Init()
{
    // 画像読み込み
    PlayerTex.Load("Texture/player.png");

    // 初期位置
    pos = { 0.0f, -200.0f, 0.0f };

    // 移動設定
    velocityX = 0.0f;
    accel = 0.5f;
    maxSpeed = 10.0f;

    // アニメーション設定
    animFrame = 0;
    animTimer = 0;
    animSpeed = 30;
}

void Player::Update()
{
    bool left = GetAsyncKeyState(VK_LEFT) & 0x8000;
    bool right = GetAsyncKeyState(VK_RIGHT) & 0x8000;

    // 加速処理
    if (left)
    {
        velocityX -= accel;
    }
    else if (right)
    {
        velocityX += accel;
    }
    else
    {
        velocityX *= 0.8f; // 減速
    }

    // 最大速度制限
    if (velocityX > maxSpeed)  velocityX = maxSpeed;
    if (velocityX < -maxSpeed) velocityX = -maxSpeed;

    // 移動
    pos.x += velocityX;

    // 画面制限
    if (pos.x < -640.0f) pos.x = -640.0f;
    if (pos.x > 640.0f)  pos.x = 640.0f;

    // アニメーション更新
    animTimer++;
    if (animTimer >= animSpeed)
    {
        animTimer = 0;
        animFrame++;

        if (animFrame >= 4) // 4枚ループ
        {
            animFrame = 0;
        }
    }

    // 座標を行列に反映
    PlayerMat = Math::Matrix::CreateScale(0.5f, 0.5f, 1.0f) * Math::Matrix::CreateTranslation(pos.x, pos.y, 0);
}

void Player::Draw()
{
    // 画像を4分割して表示
    int width = 1408/4;
    int height = 768;

    int x = animFrame * 345;

    Math::Rectangle rect = { x, 0, 350, height };
   // Math::Rectangle rect = { 0, 0, width, height };

    SHADER.m_spriteShader.SetMatrix(PlayerMat);
    SHADER.m_spriteShader.DrawTex(&PlayerTex, rect, 1.0f);
}

void Player::Release()
{
}