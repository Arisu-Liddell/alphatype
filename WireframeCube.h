#ifndef WIREFRAME_CUBE_H
#define WIREFRAME_CUBE_H

#include "Graphics.h"
#include "Camera.h"
#include "Sprite.h"
#include "Colors.h"

class WireframeCube
{
public:
    WireframeCube(Graphics* gfx, Camera* camera);
    ~WireframeCube() = default;
    void Draw(XMFLOAT3 position, XMFLOAT3 size, Color color);
private:
    Graphics* pGfx;
    Camera* pCamera;
    Microsoft::WRL::ComPtr<ID3D11Buffer> pVertexBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> pIndexBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> pColorBuffer;
    Microsoft::WRL::ComPtr<ID3D11PixelShader> pPixelShaderWireframe;
    Microsoft::WRL::ComPtr<ID3D11PixelShader> pPixelShader;
};

#endif