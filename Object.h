#ifndef OBJECT_H
#define OBJECT_H

#include <memory>
#include "Graphics.h"
#include "Sprite.h"
#include "Model.h"
#include "Points.h"
#include "Collision.h"

class Collision;

// オブジェクト種類
typedef enum Item_Array_tag
{
	none = 0x000,

	character_Player = 0x001,
	character_Enemy_Test = 0x002,

	environment_Block = 0x101,
	environment_BlockTiled = 0x102,
};

// オブジェクトクラス
class Object
{
public:
	// オブジェクトは描画を必要な物(Graphics,Sprite::Polygon,Model,Camera)と自分の種類を用意する
	Object(Graphics* gfx, Sprite::Polygon* polygon, Model* model, Camera* camera, Item_Array_tag tag = none)
		:
		pGfx(gfx),
		pPolygon(polygon),
		pModel(model),
		pCamera(camera),
		Tag(tag)
	{}
	Object(const Object&) = delete;
	Object& operator=(const Object&) = delete;
	virtual ~Object() = default;
	virtual void OnEnable(void) = 0;	// 再起動の時を1回やる
	virtual void Update(void) = 0;		// 更新処理
	virtual void Draw(void) = 0;		// 描画処理
	Item_Array_tag GetTag(void) const		{ return Tag; }					// オブジェクト種類をチェット
	bool IsActive(void) const				{ return IsUse; }				// 使用状態をチェット
	void Activate()							{ IsUse = true;	OnEnable(); }	// 使用始まる
	void Deactivate()						{ IsUse = false; }				// 使用終わる
	XMFLOAT3 GetPosition(void) const		{ return Position; }
	XMFLOAT3 GetSize(void) const			{ return Size; }
	XMFLOAT3 GetCollisionSize(void) const	{ return CollisionSize; }
	Sprite::Polygon* GetPolygon(void) const { return pPolygon; }
	Texture* GetTexture(void) const			{ return pTex.get(); }
	void SetCollisionOnOff(bool OnOff)		{ OnCollision = OnOff; }
	bool GetCollisionOnOff(void) const		{ return OnCollision; }
protected:
	void Transform(float X, float Y, float Z)	{ Position.x += X; Position.y += Y; Position.z += Z; }
	void SetPosition(XMFLOAT3 position)			{ Position = position; }
	void Rotation(float X, float Y, float Z)	{ Rotate.x += X; Rotate.y += Y; Rotate.z += Z; }
	void SetRotate(XMFLOAT3 rotate)				{ Rotate = rotate; }
	void Scale(float X, float Y, float Z)		{ Size.x += X; Size.y += Y; Size.z += Z; }
	void SetSize(XMFLOAT3 size)					{ Size = size; }
	void SetCollisionSize(XMFLOAT3 size)		{ CollisionSize = size; }
protected:
	// グラフィックス関するの物
	Graphics* pGfx;
	Sprite::Polygon* pPolygon;
	std::unique_ptr<Texture> pTex{ nullptr };
	Model* pModel;
	std::unique_ptr<Model::MODEL> pModelPolygon;
	Camera* pCamera;
	// 使用状態
	bool IsUse{ true };	//最初は使用できるの状態
	// 物の種類
	Item_Array_tag Tag{ none };
	// 変換
	XMFLOAT3 Position{ 0.0f, 0.0f, 0.0f };
	XMFLOAT3 Rotate{ 0.0f, 0.0f, 0.0f };
	XMFLOAT3 Size{ 1.0f, 1.0f, 1.0f };
	// コリジョン
	XMFLOAT3 CollisionSize{ 0.0f, 0.0f,0.0f };
	bool OnCollision{ false };
};

#endif