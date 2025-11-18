#include "WireframeCube.h"
#include <fstream>

WireframeCube::WireframeCube(Graphics* gfx, Camera* camera)
    : pGfx(gfx), pCamera(camera)
{
    {
        D3D11_BUFFER_DESC bd{};
        bd.Usage = D3D11_USAGE_DYNAMIC;
        bd.ByteWidth = sizeof(Vertex) * 8;
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

        pGfx->GetDevice()->CreateBuffer(&bd, NULL, pVertexBuffer.GetAddressOf());
    }

    {
        D3D11_MAPPED_SUBRESOURCE msr;
        pGfx->GetDeviceContext()->Map(pVertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

        Vertex* v = (Vertex*)msr.pData;

        constexpr float side = 0.5f;

        v[0].position = { -side, -side, -side };
        v[1].position = {  side, -side, -side };
        v[2].position = { -side,  side, -side };
        v[3].position = {  side,  side, -side };
        v[4].position = { -side, -side,  side };
        v[5].position = {  side, -side,  side };
        v[6].position = { -side,  side,  side };
        v[7].position = {  side,  side,  side };

        for (int i = 0; i < 8; i++)
        {
            v[i].texcoord = { 0.0f, 0.0f };
        }

        pGfx->GetDeviceContext()->Unmap(pVertexBuffer.Get(), 0);
    }

    {
        D3D11_BUFFER_DESC bd{};
        bd.Usage = D3D11_USAGE_DYNAMIC;
        bd.ByteWidth = sizeof(unsigned int) * 24;
        bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
        bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

        pGfx->GetDevice()->CreateBuffer(&bd, NULL, pIndexBuffer.GetAddressOf());
    }

    {
        D3D11_MAPPED_SUBRESOURCE msr;
        pGfx->GetDeviceContext()->Map(pIndexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);

        unsigned int* index = (unsigned int*)msr.pData;

        index[0] = 0; index[1] = 1;
        index[2] = 1; index[3] = 3;
        index[4] = 3; index[5] = 2;
        index[6] = 2; index[7] = 0;

        index[8] = 4; index[9] = 5;
        index[10] = 5; index[11] = 7;
        index[12] = 7; index[13] = 6;
        index[14] = 6; index[15] = 4;

        index[16] = 0; index[17] = 4;
        index[18] = 1; index[19] = 5;
        index[20] = 2; index[21] = 6;
        index[22] = 3; index[23] = 7;

        pGfx->GetDeviceContext()->Unmap(pIndexBuffer.Get(), 0);
    }

    {
        D3D11_BUFFER_DESC cbDesc = {};
        cbDesc.ByteWidth = sizeof(XMFLOAT4);
        cbDesc.Usage = D3D11_USAGE_DYNAMIC;
        cbDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        cbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

        XMFLOAT4 initialColor(1.0f, 1.0f, 1.0f, 1.0f);
        D3D11_SUBRESOURCE_DATA initData = {};
        initData.pSysMem = &initialColor;

        pGfx->GetDevice()->CreateBuffer(&cbDesc, &initData, pColorBuffer.GetAddressOf());
    }

    {
        std::ifstream psFile("shaderPixelWireframe.cso", std::ios::binary);
        if (psFile)
        {
            psFile.seekg(0, std::ios::end);
            size_t size = psFile.tellg();
            psFile.seekg(0, std::ios::beg);

            char* shaderData = new char[size];
            psFile.read(shaderData, size);

            HRESULT hr = pGfx->GetDevice()->CreatePixelShader(shaderData, size, nullptr, pPixelShaderWireframe.GetAddressOf());

            //if (FAILED(hr))
            //{
            //    OutputDebugStringA("Failed to create wireframe pixel shader\n");
            //}
            //else
            //{
            //    OutputDebugStringA("Wireframe pixel shader created successfully\n");
            //}

            delete[] shaderData;
            psFile.close();
        }
        //else
        //{
        //    OutputDebugStringA("Failed to open wireframePixelShader.cso\n");
        //}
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
}

void WireframeCube::Draw(XMFLOAT3 position, XMFLOAT3 size, Color color)
{
    pGfx->Shader_Begin();

    UINT stride = sizeof(Vertex);
    UINT offset = 0;
    pGfx->GetDeviceContext()->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);

    pGfx->GetDeviceContext()->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);

    pGfx->GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);

    struct ColorConstantBuffer
    {
        XMFLOAT4 color;
    };

    {
        D3D11_MAPPED_SUBRESOURCE mappedResource;
        HRESULT hr = pGfx->GetDeviceContext()->Map(pColorBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
        if (SUCCEEDED(hr))
        {
            ColorConstantBuffer* colorData = (ColorConstantBuffer*)mappedResource.pData;

            colorData->color.x = static_cast<float>(color.GetR()) / 255.0f;
            colorData->color.y = static_cast<float>(color.GetG()) / 255.0f;
            colorData->color.z = static_cast<float>(color.GetB()) / 255.0f;
            colorData->color.w = static_cast<float>(color.GetA()) / 255.0f;

            pGfx->GetDeviceContext()->Unmap(pColorBuffer.Get(), 0);
        }
    }

    pGfx->GetDeviceContext()->PSSetConstantBuffers(1, 1, pColorBuffer.GetAddressOf());

    if (pPixelShaderWireframe)
    {
        pGfx->GetDeviceContext()->PSSetShader(pPixelShaderWireframe.Get(), nullptr, 0);
    }

    XMMATRIX matrix = XMMatrixIdentity();
    matrix *= XMMatrixScaling(size.x, size.y, size.z);
    matrix *= XMMatrixTranslation(position.x, position.y, position.z);
    matrix *= pCamera->g_ViewMatrix;
    matrix *= pCamera->g_ProjectionMatrix;

    pGfx->Shader_SetMatrix(matrix);

    pGfx->GetDeviceContext()->DrawIndexed(24, 0, 0);

    if (pPixelShader)
    {
        pGfx->GetDeviceContext()->PSSetShader(pPixelShader.Get(), nullptr, 0);
    }
}