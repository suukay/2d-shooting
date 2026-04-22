#pragma once

class Player
{
private:
    Math::Vector2 pos;
    KdTexture PlayerTex;

    Math::Matrix PlayerMat;

    // 移動用
    float velocityX;
    float accel;
    float maxSpeed;

    // アニメーション
    int animFrame;
    int animTimer;
    int animSpeed;

public:
    void Init();
    void Update();
    void Draw();
    void Release();
};