#ifndef CAMERA_H
#define CAMERA_H

#include "Graphics.h"
#define PI (float)(3.14159265)

class Camera
{
public:
	Camera(Graphics* gfx)
		:
		pGfx(gfx)
	{
		Target = { 0.0f, 0.0f, 0.0f };
		Position.x = Target.x + sinf(Rotation.y) * cosf(Rotation.x) * radius;
		Position.y = Target.y + sinf(Rotation.x) * radius;
		Position.z = Target.z - cosf(Rotation.y) * cosf(Rotation.x) * radius;
	}
	~Camera() = default;
	void Update(XMFLOAT3 playerPos)
	{
		Target = playerPos;
		Position.x = Target.x + sinf(Rotation.y) * cosf(Rotation.x) * radius;
		Position.y = Target.y + sinf(Rotation.x) * radius;
		Position.z = Target.z - cosf(Rotation.y) * cosf(Rotation.x) * radius;
	}
	void Draw()
	{
		//ビューマトリクス
		XMFLOAT3 up = XMFLOAT3(0.0f, 1.0f, 0.0f);
		g_ViewMatrix = XMMatrixLookAtLH(XMLoadFloat3(&Position), XMLoadFloat3(&Target), XMLoadFloat3(&up));
		//プロジエクションマトリクス
		g_ProjectionMatrix = XMMatrixPerspectiveFovLH(1.0f, (float)pGfx->ScreenWidth / pGfx->ScreenHeight, 0.01f, 1000.0f);
	}
private:
	Graphics* pGfx;
	XMFLOAT3 Position;
	XMFLOAT3 Target;
	XMFLOAT3 Rotation{ PI / 6.0f,0.0f,0.0f };
	float radius{ 80.0f };
public:
	XMMATRIX g_ViewMatrix{};
	XMMATRIX g_ProjectionMatrix{};
};

#endif