#ifndef TEXTURE_H
#define TEXTURE_H
#include <string>
#include <d3d11.h>
#include <wrl.h>

class Texture
{
public:
	Texture(ID3D11Device* device, const std::wstring& texture_filename);
	Texture(const Texture&) = delete;
	Texture& operator=(const Texture&) = delete;
	~Texture() {};
	ID3D11ShaderResourceView* GetTexture(void);
	int TextureGetWidth(void) const;
	int TextureGetHeight(void) const;
private:
	std::wstring filename;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> pShaderResourceView;
	int width;
	int height;
};

#endif