#ifndef DIRECTX_H
#define DIRECTX_H

#define NOMINMAX
#include <Windows.h>
#include <d3d11.h>
#include <wrl.h>
#include <DirectXMath.h>
using namespace DirectX;
#include <fstream>
#include "debug_ostream.h"

#define SCREEN_WIDTH	(1280)	
#define SCREEN_HEIGHT	(720)	

struct Vertex
{
	XMFLOAT3 position;//頂点座標
	XMFLOAT2 texcoord;//テキスチャ座標
};

class Graphics
{
public:
	Graphics(HWND hWnd);
	Graphics(const Graphics&) = delete;
	Graphics& operator=(const Graphics&) = delete;
	~Graphics() {};
	ID3D11Device* GetDevice(void);
	ID3D11DeviceContext* GetDeviceContext(void);
	void Clear(void);
	void Present(void);
	void Shader_SetMatrix(const DirectX::XMMATRIX& matrix);
	void Shader_Begin(void);
	void SetDepthEnable(bool DepthEnable);
	void DrawString(const wchar_t* text, float x, float y);  // 矩形プレースホルダ版
	void DrawPlaceholderRect(float x, float y, float w, float h);



	void EnableAlphaBlending()
	{
		float blendFactor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
		GetDeviceContext()->OMSetBlendState(pBlendState.Get(), blendFactor, 0xffffffff);
	}
private:
	Microsoft::WRL::ComPtr<ID3D11Device>				pDevice;
	Microsoft::WRL::ComPtr<ID3D11DeviceContext>			pDeviceContext;
	Microsoft::WRL::ComPtr<IDXGISwapChain>				pSwapChain;
	Microsoft::WRL::ComPtr<ID3D11Texture2D>				pDepthStencilTexture;
	Microsoft::WRL::ComPtr<ID3D11RenderTargetView>		pRenderTargetView;
	Microsoft::WRL::ComPtr<ID3D11DepthStencilView>		pDepthStencilView;

	Microsoft::WRL::ComPtr<ID3D11RasterizerState>		pRasterizerState;
	Microsoft::WRL::ComPtr<ID3D11BlendState>			pBlendState;
	Microsoft::WRL::ComPtr<ID3D11DepthStencilState>		pDepthStencilStateDepthDisable;
	Microsoft::WRL::ComPtr<ID3D11DepthStencilState>		pDepthStencilStateDepthEnable;

	Microsoft::WRL::ComPtr<ID3D11VertexShader>			pVertexShader;
	Microsoft::WRL::ComPtr<ID3D11InputLayout>			pInputLayout;
	Microsoft::WRL::ComPtr<ID3D11Buffer>				pVertexBuffer;
	Microsoft::WRL::ComPtr<ID3D11PixelShader>			pPixelShader;
	Microsoft::WRL::ComPtr<ID3D11SamplerState>			pSamplerState;


	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView>	pSysBufferTextureView;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> pWhiteTexture;

public:
	static constexpr int ScreenWidth = SCREEN_WIDTH;	//ウインドウの幅
	static constexpr int ScreenHeight = SCREEN_HEIGHT;	//ウインドウの高さ
};
#endif