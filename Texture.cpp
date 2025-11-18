#include "Texture.h"
#include "DirectXTex.h"
using namespace DirectX;
#include "Graphics.h"
#include <string>

#if _DEBUG
#pragma comment(lib, "DirectXTex_Debug.lib")
#else
#pragma comment(lib, "DirectXTex_Release.lib")
#endif

Texture::Texture(ID3D11Device* device, const std::wstring& texture_filename)
{
	// テクスチャ読み込み
	TexMetadata metadata;
	ScratchImage image;
	LoadFromWICFile(texture_filename.c_str(), WIC_FLAGS_NONE, &metadata, image);
	CreateShaderResourceView(device, image.GetImages(), image.GetImageCount(), metadata, pShaderResourceView.GetAddressOf());
	width = (int)metadata.width;
	height = (int)metadata.height;
	filename = texture_filename;

	if (!pShaderResourceView) MessageBoxW(NULL, L"ファイルが読み込めなかった", texture_filename.c_str(), MB_ICONEXCLAMATION | MB_OK);
}

ID3D11ShaderResourceView* Texture::GetTexture(void)
{
	return pShaderResourceView.Get();
}

int Texture::TextureGetWidth() const
{
	return width;
}

int Texture::TextureGetHeight() const
{
	return height;
}