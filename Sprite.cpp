#include "Sprite.h"
#define PI (float)(3.14159265)

/*------------------------------------------------------------------------------
   Sprite
------------------------------------------------------------------------------*/
Sprite::Sprite(Graphics* gfx, Camera* camera)
	:
	pGfx(gfx),
	pCamera(camera)
{
	//頂点バッファ生成
	D3D11_BUFFER_DESC bd{};
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = sizeof(Vertex) * 4;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	pGfx->GetDevice()->CreateBuffer(&bd, NULL, pVertexBuffer.GetAddressOf());
}

void Sprite::SpriteDraw(float posX, float posY, float posZ, float sizeX, float sizeY, float sizeZ, float posU, float posV, float sizeU, float sizeV)
{
	pGfx->EnableAlphaBlending();


	//頂点バッファにデータを設定
	D3D11_MAPPED_SUBRESOURCE msr;
	pGfx->GetDeviceContext()->Map(pVertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

	Vertex* v = (Vertex*)msr.pData;

	v[0].position = { -sizeX * 0.5f, +sizeY * 0.5f, 0.0f };
	v[1].position = { +sizeX * 0.5f, +sizeY * 0.5f, 0.0f };
	v[2].position = { -sizeX * 0.5f, -sizeY * 0.5f, 0.0f };
	v[3].position = { +sizeX * 0.5f, -sizeY * 0.5f, 0.0f };

	v[0].texcoord = { posU,			posV };
	v[1].texcoord = { posU + sizeU,	posV };
	v[2].texcoord = { posU,			posV + sizeV };
	v[3].texcoord = { posU + sizeU,	posV + sizeV };

	pGfx->GetDeviceContext()->Unmap(pVertexBuffer.Get(), 0);

	//シェーダー設定
	pGfx->Shader_Begin();

	//頂点バッファ設定
	UINT stride = sizeof(Vertex);
	UINT offset = 0;
	pGfx->GetDeviceContext()->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);

	//プリミティブトポロジ設定
	pGfx->GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	//頂点シエ-ダ-に変換行列を設定
	XMMATRIX matrix = XMMatrixIdentity();
	//移動マトリクス
	matrix *= XMMatrixTranslation(posX, posY, posZ);
	//ビューマトリクス
	matrix *= pCamera->g_ViewMatrix;
	matrix *= pCamera->g_ProjectionMatrix;

	pGfx->Shader_SetMatrix(matrix);

	//ポリゴン描画
	pGfx->GetDeviceContext()->Draw(4, 0);
}

void Sprite::SpriteDrawMatUV(float posX, float posY, float sizeX, float sizeY, float posU, float posV, float sizeU, float sizeV, float rad, float scale)
{
	//頂点バッファにデータを設定
	D3D11_MAPPED_SUBRESOURCE msr;
	pGfx->GetDeviceContext()->Map(pVertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

	Vertex* v = (Vertex*)msr.pData;

	v[0].position = { -sizeX * 0.5f, -sizeY * 0.5f, 0.0f };
	v[1].position = { +sizeX * 0.5f, -sizeY * 0.5f, 0.0f };
	v[2].position = { -sizeX * 0.5f, +sizeY * 0.5f, 0.0f };
	v[3].position = { +sizeX * 0.5f, +sizeY * 0.5f, 0.0f };


	v[0].texcoord = { posU,			posV };
	v[1].texcoord = { posU + sizeU,	posV };
	v[2].texcoord = { posU,			posV + sizeV };
	v[3].texcoord = { posU + sizeU,	posV + sizeV };

	pGfx->GetDeviceContext()->Unmap(pVertexBuffer.Get(), 0);

	//シェーダー設定
	pGfx->Shader_Begin();

	//頂点シエ-ダ-に変換行列を設定
	XMMATRIX matrix = XMMatrixIdentity();
	//拡大縮小マトリクス
	matrix *= XMMatrixScaling(1.0f + scale, 1.0f + scale, 1.0f);
	//回転マトリクス
	matrix *= XMMatrixRotationZ(rad * PI / 180);
	//移動マトリクス
	matrix *= XMMatrixTranslation(posX, posY, 0.0f);
	//プロジエクションマトリクス
	matrix *= XMMatrixOrthographicOffCenterLH(0.0f, pGfx->ScreenWidth, pGfx->ScreenHeight, 0.0f, 0.0f, 1.0f);
	pGfx->Shader_SetMatrix(matrix);

	//頂点バッファ設定
	UINT stride = sizeof(Vertex);
	UINT offset = 0;
	pGfx->GetDeviceContext()->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);

	//プリミティブトポロジ設定
	pGfx->GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	//ポリゴン描画
	pGfx->GetDeviceContext()->Draw(4, 0);
}


/*------------------------------------------------------------------------------
   Polygon
------------------------------------------------------------------------------*/
void Sprite::Polygon::Update()
{
	g_Count++;

	if (g_Count == 60) g_Count = 0;
}

int Sprite::Polygon::PolygonGetCount(void)
{
	return g_Count;
}

void Sprite::Polygon::PolygonRectDraw(float posX, float posY, float posZ, float sizeX, float sizeY, float sizeZ, 
									  int numU, int numV, int startTex, int totalTex, int frameNum, Texture* pTexture, bool isFlip)
{
	//テキスチャ設定
	ID3D11ShaderResourceView* texture = pTexture->GetTexture();
	parentSprite->pGfx->GetDeviceContext()->PSSetShaderResources(0, 1, &texture);

	//テキスチャの番号を計算する
	int frameNo = frameNum % totalTex + startTex - 1;

	//テキスチャの位置を計算する、
	int posU = frameNo % numU;
	int posV = frameNo / numU;

	if (isFlip) parentSprite->SpriteDraw(posX, posY, posZ, sizeX, sizeY, sizeZ, (float)(posU + 1) / numU, (float)posV / numV, (float)-1 / numU, (float)1 / numV);
	else parentSprite->SpriteDraw(posX, posY, posZ, sizeX, sizeY, sizeZ, (float)posU / numU, (float)posV / numV, (float)1 / numU, (float)1 / numV);
	
}

void Sprite::Polygon::PolygonRectDraw(XMFLOAT3 pos, XMFLOAT3 size, int numU, int numV, int startTex, int totalTex, int frameNum, Texture* pTexture, bool isFlip)
{
	PolygonRectDraw(pos.x, pos.y, pos.z, size.x, size.y, size.z, numU, numV, startTex, totalTex, frameNum, pTexture, isFlip);
}
