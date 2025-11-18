#ifndef BLOCK_H
#define BLOCK_H

#include "Object.h"

class Block : public Object
{
public:
	Block(Graphics* gfx, Sprite::Polygon* polygon, Model* model, Camera* camera, Item_Array_tag tag, XMFLOAT3 position, XMFLOAT3 size, XMFLOAT3 collisionSize, bool onCollision)
		:
		Object(gfx, polygon, model, camera, tag)
	{	
		SetPosition(position);
		SetSize(size);
		SetCollisionSize(collisionSize);
		SetCollisionOnOff(onCollision);
		pModelPolygon.reset(pModel->ModelLoad("asset\\model\\cube.fbx"));
	}
	void OnEnable(void) override {}
	void Update(void) override {}
	void Draw(void) override
	{
		pModel->ModelDraw(pModelPolygon.get(), Position, Rotate, Size);

#ifdef _DEBUG
		Collision::DrawBoxWireFrame(Position, CollisionSize, pGfx, pCamera, Colors::Red);
#endif // _DEBUG
	}
};

#endif