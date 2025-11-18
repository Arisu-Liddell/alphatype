#ifndef SPRITE_H
#define SPRITE_H

#include "Graphics.h"
#include "Texture.h"
#include "Camera.h"
#include <memory>

class Sprite
{
public:
	Sprite(Graphics* gfx, Camera* camera);
	Sprite(const Sprite&) = delete;
	Sprite& operator=(const Sprite&) = delete;
	~Sprite() = default;
private:
	void SpriteDraw(float posX, float posY, float posZ, float sizeX, float sizeY, float sizeZ, float posU, float posV, float sizeU, float sizeV);
	void SpriteDrawMatUV(float posX, float posY, float sizeX, float sizeY, float posU, float posV, float sizeU, float sizeV, float rad = 0.0f, float scale = 0.0f);
private:
	Microsoft::WRL::ComPtr<ID3D11Buffer> pVertexBuffer;
	Graphics* pGfx;
	Camera* pCamera;
public:
	class Polygon
	{
	public:
		Polygon(Sprite* parent) : parentSprite(parent), g_Count(0) {};
		Polygon(const Polygon&) = delete;
		Polygon& operator=(const Polygon&) = delete;
		~Polygon() = default;
		void Update(void);
		int PolygonGetCount(void);
		void PolygonRectDraw(float posX, float posY, float posZ, float sizeX, float sizeY, float sizeZ, 
							 int numU, int numV, int startTex, int totalTex, int frameNum, Texture* pTexture, bool isFlip);
		void PolygonRectDraw(XMFLOAT3 pos, XMFLOAT3 size, int numU, int numV, int startTex, int totalTex, int frameNum, Texture* pTexture, bool isFlip);
	private:
		Sprite* parentSprite;
		int g_Count;
	};
};

#endif