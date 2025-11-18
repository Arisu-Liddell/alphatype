#ifndef MODEL_H
#define MODEL_H

#include "Graphics.h"
#include "Camera.h"
#include "DirectXTex.h"
#include <unordered_map>
#include "assimp/cimport.h"
#include "assimp/scene.h"
#include "assimp/postprocess.h"
#include "assimp/matrix4x4.h"
#pragma comment (lib, "assimp-vc143-mt.lib")

class Model
{
public:
	struct MODEL
	{
		const aiScene* AiScene = nullptr;

		ID3D11Buffer** VertexBuffer;
		ID3D11Buffer** IndexBuffer;

		std::unordered_map<std::string, ID3D11ShaderResourceView*> Texture;
	};

	Model(Graphics* gfx, Camera* camera) : pGfx(gfx), pCamera(camera) {};
	~Model() = default;
	MODEL* ModelLoad(const char* FileName);
	void ModelRelease(MODEL* model);
	void ModelDraw(MODEL* model, XMFLOAT3 Position, XMFLOAT3 Rotation, XMFLOAT3 Scale);
private:
	Graphics* pGfx;
	Camera* pCamera;
};

#endif