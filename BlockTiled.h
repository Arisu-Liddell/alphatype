#ifndef BLOCK_TILED_H
#define BLOCK_TILED_H

#include "Object.h"

class BlockTiled : public Object
{
public:
	BlockTiled(Graphics* gfx, Sprite::Polygon* polygon, Model* model, Camera* camera, Item_Array_tag tag, 
			   XMFLOAT3 position, float blockSide, XMFLOAT2 numXZ,bool onCollision)
		:
		Object(gfx, polygon, model, camera, tag)
	{
		SetPosition(position);
		SetSize(XMFLOAT3(numXZ.x * blockSide, blockSide, numXZ.y * blockSide));
		SetCollisionSize(XMFLOAT3(numXZ.x * blockSide, blockSide, numXZ.y * blockSide));
		SetCollisionOnOff(onCollision);
		

		//頂点バッファ生成
		{
			D3D11_BUFFER_DESC bd{};
			bd.Usage = D3D11_USAGE_DYNAMIC;
			bd.ByteWidth = sizeof(Vertex) * 24;
			bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
			bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

			pGfx->GetDevice()->CreateBuffer(&bd, NULL, pVertexBuffer.GetAddressOf());
		}

		//頂点バッファにデータを設定
		{
			D3D11_MAPPED_SUBRESOURCE msr;
			pGfx->GetDeviceContext()->Map(pVertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

			Vertex* v = (Vertex*)msr.pData;

			constexpr float side = 0.5f;

			//上
			v[0].position = { -side,  side,  side }; v[0].texcoord = { 0.0f,	0.0f };
			v[1].position = {  side,  side,  side }; v[1].texcoord = { numXZ.x,	0.0f };
			v[2].position = { -side,  side, -side }; v[2].texcoord = { 0.0f,	numXZ.y };
			v[3].position = {  side,  side, -side }; v[3].texcoord = { numXZ.x,	numXZ.y };
			//前
			v[4].position = { -side,  side, -side }; v[4].texcoord = { 0.0f,	0.25f };
			v[5].position = {  side,  side, -side }; v[5].texcoord = { numXZ.x,	0.25f };
			v[6].position = { -side, -side, -side }; v[6].texcoord = { 0.0f,	0.5f };
			v[7].position = {  side, -side, -side }; v[7].texcoord = { numXZ.x,	0.5f };
			//下
			v[8].position =  { -side, -side, -side }; v[8].texcoord =  { 0.0f,	  0.75f };
			v[9].position =  {  side, -side, -side }; v[9].texcoord =  { numXZ.x, 0.75f };
			v[10].position = { -side, -side,  side }; v[10].texcoord = { 0.0f,	  1.0f };
			v[11].position = {  side, -side,  side }; v[11].texcoord = { numXZ.x, 1.0f };
			//後
			v[12].position = {  side,  side, side }; v[12].texcoord = { 0.0f,	 0.25f };
			v[13].position = { -side,  side, side }; v[13].texcoord = { numXZ.x, 0.25f };
			v[14].position = {  side, -side, side }; v[14].texcoord = { 0.0f,	 0.5f };
			v[15].position = { -side, -side, side }; v[15].texcoord = { numXZ.x, 0.5f };
			//左
			v[16].position = { -side,  side,  side }; v[16].texcoord = { 0.0f,	  0.25f };
			v[17].position = { -side,  side, -side }; v[17].texcoord = { numXZ.y, 0.25f };
			v[18].position = { -side, -side,  side }; v[18].texcoord = { 0.0f,	  0.5f };
			v[19].position = { -side, -side, -side }; v[19].texcoord = { numXZ.y, 0.5f };
			//右
			v[20].position = { side,  side, -side }; v[20].texcoord = { 0.0f,	 0.25f };
			v[21].position = { side,  side,  side }; v[21].texcoord = { numXZ.y, 0.25f };
			v[22].position = { side, -side, -side }; v[22].texcoord = { 0.0f,	 0.5f };
			v[23].position = { side, -side,  side }; v[23].texcoord = { numXZ.y, 0.5f };

			pGfx->GetDeviceContext()->Unmap(pVertexBuffer.Get(), 0);
		}


		//インデックスバッファ生成
		{
			D3D11_BUFFER_DESC bd{};
			bd.Usage = D3D11_USAGE_DYNAMIC;
			bd.ByteWidth = sizeof(unsigned int) * 36;
			bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
			bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

			pGfx->GetDevice()->CreateBuffer(&bd, NULL, pIndexBuffer.GetAddressOf());
		}

		//インデックスバッファにデータを設定
		{
			D3D11_MAPPED_SUBRESOURCE msr;
			pGfx->GetDeviceContext()->Map(pIndexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

			unsigned int* index = (unsigned int*)msr.pData;

			for (int i = 0;i < 6;i++)
			{
				index[i * 6 + 0] = i * 4 + 0;
				index[i * 6 + 1] = i * 4 + 1;
				index[i * 6 + 2] = i * 4 + 2;
				index[i * 6 + 3] = i * 4 + 1;
				index[i * 6 + 4] = i * 4 + 3;
				index[i * 6 + 5] = i * 4 + 2;
			}

			pGfx->GetDeviceContext()->Unmap(pIndexBuffer.Get(), 0);
		}

		{
			std::ifstream psFile("shaderPixelTiled.cso", std::ios::binary);
			if (psFile)
			{
				psFile.seekg(0, std::ios::end);
				size_t size = psFile.tellg();
				psFile.seekg(0, std::ios::beg);

				char* shaderData = new char[size];
				psFile.read(shaderData, size);

				HRESULT hr = pGfx->GetDevice()->CreatePixelShader(shaderData, size, nullptr, pPixelShaderTiled.GetAddressOf());

				delete[] shaderData;
				psFile.close();
			}
		}
		{
			std::ifstream psFile("shaderPixel2D.cso", std::ios::binary);
			if (psFile)
			{
				psFile.seekg(0, std::ios::end);
				size_t size = psFile.tellg();
				psFile.seekg(0, std::ios::beg);

				char* shaderData = new char[size];
				psFile.read(shaderData, size);

				HRESULT hr = pGfx->GetDevice()->CreatePixelShader(shaderData, size, nullptr, pPixelShader.GetAddressOf());
			}
		}

		pTex = std::make_unique<Texture>(pGfx->GetDevice(), L"asset\\texture\\block_field.png");
	}
	void OnEnable(void) override {}
	void Update(void) override {}
	void Draw(void) override
	{
		//シェーダー設定
		pGfx->Shader_Begin();

		//頂点バッファ設定
		UINT stride = sizeof(Vertex);
		UINT offset = 0;
		pGfx->GetDeviceContext()->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);

		//インデックスバッファ設定
		pGfx->GetDeviceContext()->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);

		//プリミティブトポロジ設定
		pGfx->GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		//テキスチャ設定
		ID3D11ShaderResourceView* texture = pTex->GetTexture();
		pGfx->GetDeviceContext()->PSSetShaderResources(0, 1, &texture);


		pGfx->GetDeviceContext()->PSSetShader(pPixelShaderTiled.Get(), nullptr, 0);
		//頂点シエ-ダ-に変換行列を設定
		XMMATRIX matrix = XMMatrixIdentity();
		//拡大縮小マトリクス
		matrix *= XMMatrixScaling(Size.x, Size.y, Size.z);
		//移動マトリクス
		matrix *= XMMatrixTranslation(Position.x, Position.y, Position.z);

		//ビューマトリクス
		matrix *= pCamera->g_ViewMatrix;
		matrix *= pCamera->g_ProjectionMatrix;

		pGfx->Shader_SetMatrix(matrix);

		//ポリゴン描画
		pGfx->GetDeviceContext()->DrawIndexed(6u, 0u, 0u);
		pGfx->GetDeviceContext()->PSSetShader(pPixelShader.Get(), nullptr, 0);
		pGfx->GetDeviceContext()->DrawIndexed(30u, 6u, 0u);

#ifdef _DEBUG
		Collision::DrawBoxWireFrame(Position, CollisionSize, pGfx, pCamera, Colors::Red);
#endif // _DEBUG
	}
private:
	Microsoft::WRL::ComPtr<ID3D11Buffer> pVertexBuffer;
	Microsoft::WRL::ComPtr<ID3D11Buffer> pIndexBuffer;
	Microsoft::WRL::ComPtr<ID3D11PixelShader> pPixelShaderTiled;
	Microsoft::WRL::ComPtr<ID3D11PixelShader> pPixelShader;
};

#endif