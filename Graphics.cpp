#include "Graphics.h"
#pragma comment (lib,"d3d11.lib")

Graphics::Graphics(HWND hWnd)
{
	/////////////////////////////////////////////////////////////
	//デバイス、スワップチェイン、コンテキスト生成
	DXGI_SWAP_CHAIN_DESC swapChain = {};
	swapChain.BufferCount = 1;
	swapChain.BufferDesc.Width = ScreenWidth;
	swapChain.BufferDesc.Height = ScreenHeight;
	swapChain.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChain.BufferDesc.RefreshRate.Denominator = 1;
	swapChain.BufferDesc.RefreshRate.Numerator = 60;
	swapChain.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChain.OutputWindow = hWnd;
	swapChain.SampleDesc.Count = 1;
	swapChain.SampleDesc.Quality = 0;
	swapChain.Windowed = TRUE;

	D3D_FEATURE_LEVEL feature_level = D3D_FEATURE_LEVEL_11_0;

	// デバイスとフロント/バックバッファを作成する
	HRESULT hr = D3D11CreateDeviceAndSwapChain(NULL,
		D3D_DRIVER_TYPE_HARDWARE,
		NULL,
		0,
		NULL,
		0,
		D3D11_SDK_VERSION,
		&swapChain,
		pSwapChain.GetAddressOf(),
		pDevice.GetAddressOf(),
		&feature_level,
		pDeviceContext.GetAddressOf());

	if (FAILED(hr))
	{
		//メッセージボックスなどによるエラー表示
		return;
	}

	//レンダーターゲットビュー生成
	ID3D11Texture2D* pBackBuffer = NULL;
	pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&pBackBuffer);
	pDevice->CreateRenderTargetView(pBackBuffer, NULL, pRenderTargetView.GetAddressOf());
	pBackBuffer->Release();

	//デプスステンシル用テクスチャ作成
	D3D11_TEXTURE2D_DESC texDesc;
	texDesc.Width = swapChain.BufferDesc.Width;
	texDesc.Height = swapChain.BufferDesc.Height;
	texDesc.MipLevels = 1;
	texDesc.ArraySize = 1;
	texDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	texDesc.SampleDesc.Count = 1;
	texDesc.SampleDesc.Quality = 0;
	texDesc.Usage = D3D11_USAGE_DEFAULT;
	texDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
	texDesc.CPUAccessFlags = 0;
	texDesc.MiscFlags = 0;
	pDevice->CreateTexture2D(&texDesc, NULL, pDepthStencilTexture.GetAddressOf());

	//デプスステンシルターゲット作成
	D3D11_DEPTH_STENCIL_VIEW_DESC dsvd = {};
	dsvd.Format = texDesc.Format;
	dsvd.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
	dsvd.Flags = 0;
	pDevice->CreateDepthStencilView(pDepthStencilTexture.Get(), &dsvd, pDepthStencilView.GetAddressOf());

	//デバイスコンテキストレンダーターゲットビューとデブスステンシルビューを設定
	pDeviceContext->OMSetRenderTargets(1, pRenderTargetView.GetAddressOf(), pDepthStencilView.Get());

	//ビューボードを設定
	D3D11_VIEWPORT viewPort;
	viewPort.Width = float(ScreenWidth);
	viewPort.Height = float(ScreenHeight);
	viewPort.MinDepth = 0.0f;
	viewPort.MaxDepth = 1.0f;
	viewPort.TopLeftX = 0;
	viewPort.TopLeftY = 0;
	pDeviceContext->RSSetViewports(1, &viewPort);

	//ラスタライズステートの作成
	D3D11_RASTERIZER_DESC rasterDesc = {};
	rasterDesc.FillMode = D3D11_FILL_SOLID;
	rasterDesc.CullMode = D3D11_CULL_BACK;
	rasterDesc.DepthClipEnable = TRUE;
	rasterDesc.MultisampleEnable = FALSE;
	pDevice->CreateRasterizerState(&rasterDesc, pRasterizerState.GetAddressOf());

	//デバイスコンテキストにラスタライザーステートを設定
	pDeviceContext->RSSetState(pRasterizerState.Get());

	//ブレンドステート設定
	D3D11_BLEND_DESC blendDesc = {};
	blendDesc.AlphaToCoverageEnable = FALSE;
	blendDesc.IndependentBlendEnable = FALSE;
	blendDesc.RenderTarget[0].BlendEnable = TRUE;
	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
	blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
	float blend_factor[4] = { 0.0f,0.0f,0.0f,0.0f };
	pDevice->CreateBlendState(&blendDesc, pBlendState.GetAddressOf());

	pDeviceContext->OMSetBlendState(pBlendState.Get(), blend_factor, 0xffffffff);

	//深度ステンシルステート設定
	D3D11_DEPTH_STENCIL_DESC depthStencilDesc = {};
	depthStencilDesc.DepthEnable = FALSE;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS;
	depthStencilDesc.StencilEnable = FALSE;
	pDevice->CreateDepthStencilState(&depthStencilDesc, pDepthStencilStateDepthDisable.GetAddressOf());

	depthStencilDesc.DepthEnable = TRUE;
	pDevice->CreateDepthStencilState(&depthStencilDesc, pDepthStencilStateDepthEnable.GetAddressOf());

	pDeviceContext->OMSetDepthStencilState(pDepthStencilStateDepthDisable.Get(), NULL);

	//シェーダーリソースビューの作成
	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
	srvDesc.Format = texDesc.Format;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	srvDesc.Texture2D.MipLevels = 1;
	pDevice->CreateShaderResourceView(
		pDepthStencilTexture.Get(),
		&srvDesc,
		pSysBufferTextureView.GetAddressOf()
	);
	// ----------------------------
// 1x1 白テクスチャ作成（DrawStringプレースホルダ用）
// ----------------------------
	UINT whitePixel = 0xFFFFFFFF; // ARGB = (255,255,255,255)

	D3D11_TEXTURE2D_DESC texDescWhite = {};
	texDescWhite.Width = 1;
	texDescWhite.Height = 1;
	texDescWhite.MipLevels = 1;
	texDescWhite.ArraySize = 1;
	texDescWhite.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	texDescWhite.SampleDesc.Count = 1;
	texDescWhite.SampleDesc.Quality = 0;
	texDescWhite.Usage = D3D11_USAGE_IMMUTABLE;
	texDescWhite.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	texDescWhite.CPUAccessFlags = 0;
	texDescWhite.MiscFlags = 0;

	D3D11_SUBRESOURCE_DATA whiteData = {};
	whiteData.pSysMem = &whitePixel;
	whiteData.SysMemPitch = sizeof(UINT);

	Microsoft::WRL::ComPtr<ID3D11Texture2D> whiteTex;
	pDevice->CreateTexture2D(&texDescWhite, &whiteData, whiteTex.GetAddressOf());

	pDevice->CreateShaderResourceView(
		whiteTex.Get(),
		nullptr,
		pWhiteTexture.GetAddressOf()
	);

	//////////////////////////////////////////
	// シェーダーの作成
	if (!pDevice || !pDeviceContext) hal::dout << "Shader_Initialize() : 与えられたデバイスかコンテキストが不正です" << std::endl;

	// 事前コンパイル済み頂点シェーダーの読み込み
	std::ifstream ifs_vs("shaderVertex2D.cso", std::ios::binary);

	if (!ifs_vs) MessageBox(nullptr, L"頂点シェーダーの読み込みに失敗しました\n\shaderVertex2D.cso", L"エラー", MB_OK);

	// ファイルサイズを取得
	ifs_vs.seekg(0, std::ios::end); // ファイルポインタを末尾に移動
	std::streamsize filesize = ifs_vs.tellg(); // ファイルポインタの位置を取得（つまりファイルサイズ）
	ifs_vs.seekg(0, std::ios::beg); // ファイルポインタを先頭に戻す

	// バイナリデータを格納するためのバッファを確保
	unsigned char* vsbinary_pointer = new unsigned char[filesize];

	ifs_vs.read((char*)vsbinary_pointer, filesize); // バイナリデータを読み込む
	ifs_vs.close(); // ファイルを閉じる

	// 頂点シェーダーの作成
	hr = pDevice->CreateVertexShader(vsbinary_pointer, filesize, nullptr, pVertexShader.GetAddressOf());

	if (FAILED(hr)) {
		hal::dout << "Shader_Initialize() : 頂点シェーダーの作成に失敗しました" << std::endl;
		delete[] vsbinary_pointer; // メモリリークしないようにバイナリデータのバッファを解放
	}

	// 頂点レイアウトの定義
	D3D11_INPUT_ELEMENT_DESC layout[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,	  0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0}
	};

	UINT num_elements = ARRAYSIZE(layout); // 配列の要素数を取得

	// 頂点レイアウトの作成
	hr = pDevice->CreateInputLayout(layout, num_elements, vsbinary_pointer, filesize, pInputLayout.GetAddressOf());

	delete[] vsbinary_pointer; // バイナリデータのバッファを解放

	if (FAILED(hr)) hal::dout << "Shader_Initialize() : 頂点レイアウトの作成に失敗しました" << std::endl;

	// 頂点シェーダー用定数バッファの作成
	D3D11_BUFFER_DESC buffer_desc{};
	buffer_desc.ByteWidth = sizeof(XMMATRIX); // バッファのサイズ
	buffer_desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER; // バインドフラグ

	pDevice->CreateBuffer(&buffer_desc, nullptr, pVertexBuffer.GetAddressOf());

	// 事前コンパイル済みピクセルシェーダーの読み込み
	std::ifstream ifs_ps("shaderPixel2D.cso", std::ios::binary);
	if (!ifs_ps) MessageBox(nullptr, L"ピクセルシェーダーの読み込みに失敗しました\n\shaderPixel2D.cso", L"エラー", MB_OK);

	ifs_ps.seekg(0, std::ios::end);
	filesize = ifs_ps.tellg();
	ifs_ps.seekg(0, std::ios::beg);

	unsigned char* psbinary_pointer = new unsigned char[filesize];
	ifs_ps.read((char*)psbinary_pointer, filesize);
	ifs_ps.close();

	// ピクセルシェーダーの作成
	hr = pDevice->CreatePixelShader(psbinary_pointer, filesize, nullptr, pPixelShader.GetAddressOf());

	delete[] psbinary_pointer; // バイナリデータのバッファを解放

	if (FAILED(hr)) hal::dout << "Shader_Initialize() : ピクセルシェーダーの作成に失敗しました" << std::endl;

	//サンプラーステート設定
	D3D11_SAMPLER_DESC samplerDesc = {};
	samplerDesc.Filter = D3D11_FILTER_COMPARISON_MIN_MAG_MIP_LINEAR;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.MipLODBias = 0;
	samplerDesc.MaxAnisotropy = 16;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
	samplerDesc.MinLOD = 0;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

	ID3D11SamplerState* samplerState;
	pDevice->CreateSamplerState(&samplerDesc, pSamplerState.GetAddressOf());

	pDeviceContext->PSSetSamplers(0, 1, pSamplerState.GetAddressOf());
}

ID3D11Device* Graphics::GetDevice(void)
{
	return pDevice.Get();
}

ID3D11DeviceContext* Graphics::GetDeviceContext(void)
{
	return pDeviceContext.Get();
}

//==================================================
//バックバッファクリア
//==================================================
void Graphics::Clear(void)
{
	if (!pRenderTargetView) return;
	//バックバッファクリア
	float clear_color[4] = { 0.0f,0.0f,0.0f,1.0f };
	pDeviceContext->ClearRenderTargetView(pRenderTargetView.Get(), clear_color);
	pDeviceContext->ClearDepthStencilView(pDepthStencilView.Get(), D3D11_CLEAR_DEPTH, 1.0f, 0);
}

//==================================================
//プレゼント
//==================================================
void Graphics::Present(void)
{
	//バックバッファとフロントバッファの交換
	if (pSwapChain != nullptr) {
		pSwapChain->Present(0, 0);
	}
}

void Graphics::Shader_SetMatrix(const DirectX::XMMATRIX& matrix)
{
	// 定数バッファ格納用行列の構造体を定義
	XMFLOAT4X4 transpose;

	// 行列を転置して定数バッファ格納用行列に変換
	XMStoreFloat4x4(&transpose, XMMatrixTranspose(matrix));

	// 定数バッファに行列をセット
	pDeviceContext->UpdateSubresource(pVertexBuffer.Get(), 0, nullptr, &transpose, 0, 0);
}

void Graphics::Shader_Begin()
{
	// 頂点シェーダーとピクセルシェーダーを描画パイプラインに設定
	pDeviceContext->VSSetShader(pVertexShader.Get(), nullptr, 0);
	pDeviceContext->PSSetShader(pPixelShader.Get(), nullptr, 0);

	// 頂点レイアウトを描画パイプラインに設定
	pDeviceContext->IASetInputLayout(pInputLayout.Get());

	// 定数バッファを描画パイプラインに設定
	pDeviceContext->VSSetConstantBuffers(0, 1, pVertexBuffer.GetAddressOf());
}

void Graphics::SetDepthEnable(bool DepthEnable)
{
	if (DepthEnable)
		pDeviceContext->OMSetDepthStencilState(pDepthStencilStateDepthEnable.Get(), NULL);
	else
		pDeviceContext->OMSetDepthStencilState(pDepthStencilStateDepthDisable.Get(), NULL);
}

void Graphics::DrawPlaceholderRect(float x, float y, float w, float h)
{
	if (!pWhiteTexture) return;

	struct V
	{
		XMFLOAT3 pos;
		XMFLOAT2 uv;
	};

	V verts[6] =
	{
		{ { x,     y,     0.0f }, { 0.0f, 0.0f } },
		{ { x + w,   y,     0.0f }, { 1.0f, 0.0f } },
		{ { x,     y + h,   0.0f }, { 0.0f, 1.0f } },

		{ { x + w,   y,     0.0f }, { 1.0f, 0.0f } },
		{ { x + w,   y + h,   0.0f }, { 1.0f, 1.0f } },
		{ { x,     y + h,   0.0f }, { 0.0f, 1.0f } },
	};

	// 頂点バッファ作成
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = sizeof(verts);
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	D3D11_SUBRESOURCE_DATA init = {};
	init.pSysMem = verts;

	Microsoft::WRL::ComPtr<ID3D11Buffer> vb;
	pDevice->CreateBuffer(&bd, &init, vb.GetAddressOf());

	UINT stride = sizeof(V);
	UINT offset = 0;
	pDeviceContext->IASetVertexBuffers(0, 1, vb.GetAddressOf(), &stride, &offset);
	pDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	// テクスチャ指定
	pDeviceContext->PSSetShaderResources(0, 1, pWhiteTexture.GetAddressOf());

	// 既存 2D シェーダーの利用
	Shader_Begin();

	pDeviceContext->Draw(6, 0);
}
void Graphics::DrawString(const wchar_t* text, float x, float y)
{
	// 文字は使わず、矩形だけ描くプレースホルダ

	if (!pWhiteTexture) return;

	// ここでは固定サイズの矩形（300x50）を描画
	const float rectWidth = 300.0f;
	const float rectHeight = 50.0f;

	// 画面座標(ピクセル) → NDC(-1〜+1) に変換
	const float left = 2.0f * x / ScreenWidth - 1.0f;
	const float right = 2.0f * (x + rectWidth) / ScreenWidth - 1.0f;
	const float top = 1.0f - 2.0f * y / ScreenHeight;
	const float bottom = 1.0f - 2.0f * (y + rectHeight) / ScreenHeight;

	Vertex verts[6] =
	{
		// 左上三角形
		{ XMFLOAT3(left,  top,    0.0f), XMFLOAT2(0.0f, 0.0f) },
		{ XMFLOAT3(right, top,    0.0f), XMFLOAT2(1.0f, 0.0f) },
		{ XMFLOAT3(left,  bottom, 0.0f), XMFLOAT2(0.0f, 1.0f) },

		// 右下三角形
		{ XMFLOAT3(right, top,    0.0f), XMFLOAT2(1.0f, 0.0f) },
		{ XMFLOAT3(right, bottom, 0.0f), XMFLOAT2(1.0f, 1.0f) },
		{ XMFLOAT3(left,  bottom, 0.0f), XMFLOAT2(0.0f, 1.0f) },
	};

	// 行列はとりあえず単位行列にして、クリップ空間そのままにする
	Shader_SetMatrix(XMMatrixIdentity());

	// 頂点バッファ作成
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_IMMUTABLE;
	bd.ByteWidth = sizeof(verts);
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = 0;

	D3D11_SUBRESOURCE_DATA initData = {};
	initData.pSysMem = verts;

	Microsoft::WRL::ComPtr<ID3D11Buffer> vb;
	if (FAILED(pDevice->CreateBuffer(&bd, &initData, vb.GetAddressOf())))
	{
		return;
	}

	UINT stride = sizeof(Vertex);
	UINT offset = 0;
	pDeviceContext->IASetVertexBuffers(0, 1, vb.GetAddressOf(), &stride, &offset);
	pDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	// 2D用シェーダー & 入力レイアウト & 定数バッファをセット
	Shader_Begin();

	// 白テクスチャをセット
	ID3D11ShaderResourceView* srv = pWhiteTexture.Get();
	pDeviceContext->PSSetShaderResources(0, 1, &srv);

	// 描画
	pDeviceContext->Draw(6, 0);
}
