#ifndef COLLISION_H
#define COLLISION_H

#include "Object.h"
#include "WireframeCube.h"
#include "Colors.h"
#include <type_traits>
#include <memory>

class Object;

class Collision
{
public:
	template <typename T1, typename T2>
	static inline bool CheckBoxCollider(T1& objectA, T2& objectB)
	{
		// オブジェクトクラスを継承しなければならない
		static_assert(std::is_base_of<Object, T1>::value, "T1 must inherit from Object");
		static_assert(std::is_base_of<Object, T2>::value, "T2 must inherit from Object");
	
		XMFLOAT3 posA  = objectA.GetPosition();
		XMFLOAT3 sizeA = objectA.GetCollisionSize();
		XMFLOAT3 posB  = objectB.GetPosition();
		XMFLOAT3 sizeB = objectB.GetCollisionSize();

		float ALeft   = posA.x - sizeA.x / 2;
		float ARight  = posA.x + sizeA.x / 2;
		float ABottom = posA.y - sizeA.y / 2;
		float ATop    = posA.y + sizeA.y / 2;
		float ABack   = posA.z - sizeA.z / 2;
		float AFront  = posA.z + sizeA.z / 2;

		float BLeft   = posB.x - sizeB.x / 2;
		float BRight  = posB.x + sizeB.x / 2;
		float BBottom = posB.y - sizeB.y / 2;
		float BTop    = posB.y + sizeB.y / 2;
		float BBack   = posB.z - sizeB.z / 2;
		float BFront  = posB.z + sizeB.z / 2;

		if (ARight	>= BLeft	&& 
			ALeft	<= BRight	&& 
			ATop	>= BBottom	&& 
			ABottom <= BTop		&& 
			AFront	>= BBack	&& 
			ABack	<= BFront)
			return true;

		return false;
	}

	static inline bool CheckBoxCollider(XMFLOAT3 positionA, XMFLOAT3 collisionSizeA, XMFLOAT3 positionB, XMFLOAT3 collisionSizeB)
	{
		XMFLOAT3 posA =  positionA;
		XMFLOAT3 sizeA = collisionSizeA;
		XMFLOAT3 posB =  positionB;
		XMFLOAT3 sizeB = collisionSizeB;

		float ALeft   = posA.x - sizeA.x / 2;
		float ARight  = posA.x + sizeA.x / 2;
		float ABottom = posA.y - sizeA.y / 2;
		float ATop    = posA.y + sizeA.y / 2;
		float ABack   = posA.z - sizeA.z / 2;
		float AFront  = posA.z + sizeA.z / 2;

		float BLeft   = posB.x - sizeB.x / 2;
		float BRight  = posB.x + sizeB.x / 2;
		float BBottom = posB.y - sizeB.y / 2;
		float BTop    = posB.y + sizeB.y / 2;
		float BBack   = posB.z - sizeB.z / 2;
		float BFront  = posB.z + sizeB.z / 2;

		if (ARight	>= BLeft &&
			ALeft	<= BRight &&
			ATop	>= BBottom &&
			ABottom <= BTop &&
			AFront	>= BBack &&
			ABack	<= BFront)
			return true;

		return false;
	}

	static inline void DrawBoxWireFrame(XMFLOAT3 position, XMFLOAT3 collisionSize, Graphics* gfx, Camera* camera, Color color)
	{
		std::unique_ptr<WireframeCube> pWireframeCube = std::make_unique<WireframeCube>(gfx, camera);

		pWireframeCube->Draw(position, collisionSize, color);
	}
};

#endif