#pragma once
#include "silk.hpp"
#include "../../ui/pose.hpp"
#include <wincodec.h>
#include <cstring>

namespace studio::dx11 {
struct MeshRenderer {
    pose::Rig rig;
    template <class T> using Ptr = Microsoft::WRL::ComPtr<T>;
    struct Vertex {
        pose::Point p, n;
        float uv[2];
    };
    struct Header {
        char magic[4];
        UINT vertices, indices, parts, bones;
    };
    struct Part {
        UINT first, count;
    } parts[5]{};
    Ptr<ID3D11ShaderResourceView> skins[5];
    Ptr<ID3D11SamplerState> sampler;
    static constexpr UINT width = UINT(8 * pose::halfWidth), height = UINT(8 * pose::halfHeight);
    Ptr<ID3D11ShaderResourceView> surface;
    Ptr<ID3D11RenderTargetView> target;

    float previous = 10000, previousLift = 0;
    int previousStyle = -1;
    Ptr<ID3D11DepthStencilView> depth;
    Ptr<ID3D11Buffer> vertices, indices, constants;
    Ptr<ID3D11VertexShader> vertexShader;
    Ptr<ID3D11PixelShader> pixelShader;
    Ptr<ID3D11InputLayout> layout;
    Ptr<ID3D11RasterizerState> raster;
    Ptr<ID3D11DepthStencilState> depthState;

    bool loadTextures(HINSTANCE instance, Render &device) {
        using Microsoft::WRL::ComPtr;
        ComPtr<IWICImagingFactory> factory;
        if(FAILED(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory))))return false;
        for(int i=0;i<5;i++){
            HRSRC res=FindResourceW(instance,MAKEINTRESOURCEW(203+i),RT_RCDATA);
            if(!res)return false;
            auto data=static_cast<BYTE*>(LockResource(LoadResource(instance,res)));
            const DWORD size=SizeofResource(instance,res);
            ComPtr<IWICStream> stream;
            ComPtr<IWICBitmapDecoder> decoder;
            ComPtr<IWICBitmapFrameDecode> frame;
            ComPtr<IWICFormatConverter> convert;
            if(!data || FAILED(factory->CreateStream(&stream)) ||
               FAILED(stream->InitializeFromMemory(data,size)) ||
               FAILED(factory->CreateDecoderFromStream(stream.Get(),nullptr,WICDecodeMetadataCacheOnDemand,&decoder)) ||
               FAILED(decoder->GetFrame(0,&frame)) || FAILED(factory->CreateFormatConverter(&convert)))return false;
            UINT w=0,h=0;
            if(FAILED(frame->GetSize(&w,&h))||w>4096||h>4096||!w||!h)return false;
            if(FAILED(convert->Initialize(frame.Get(),GUID_WICPixelFormat32bppRGBA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom)))return false;
            std::vector<BYTE> pixels(w*h*4);
            if(FAILED(convert->CopyPixels(nullptr,w*4,UINT(pixels.size()),pixels.data())))return false;
            D3D11_TEXTURE2D_DESC desc{};
            desc.Width=w;desc.Height=h;
            desc.ArraySize=desc.SampleDesc.Count=1;
            desc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;
            desc.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_RENDER_TARGET;
            desc.MipLevels=0;desc.MiscFlags=D3D11_RESOURCE_MISC_GENERATE_MIPS;
            ComPtr<ID3D11Texture2D> texture;
            if(FAILED(device.device->CreateTexture2D(&desc,nullptr,&texture)))return false;
            device.context->UpdateSubresource(texture.Get(),0,nullptr,pixels.data(),4*w,0);
            if(FAILED(device.device->CreateShaderResourceView(texture.Get(),nullptr,&skins[i])))return false;

            device.context->GenerateMips(skins[i].Get());
        }
        return true;
    }

    bool setup(HINSTANCE instance, Render &render, Effect &effect) {
        if (!loadTextures(instance, render))
            return false;
        auto res = FindResourceW(instance, MAKEINTRESOURCEW(301), RT_RCDATA);
        if (!res)
            return false;
        auto data = static_cast<const unsigned char *>(LockResource(LoadResource(instance, res)));
        auto size = SizeofResource(instance, res);
        Header head{};
        if (!data || size < sizeof(head))
            return false;
        std::memcpy(&head, data, sizeof(head));
        const size_t start = sizeof(head) + head.parts * sizeof(Part) + head.bones * 12;
        if (std::memcmp(head.magic, "AGNT", 4) || head.parts != 5 || head.bones != 18 ||
            head.vertices != 14338 || head.indices > 2000000 ||
            size < start + size_t(head.vertices) * sizeof(Vertex) + size_t(head.indices) * 4)
            return false;
        for (int i = 0; i < 18; i++)
            std::memcpy(&rig.rest[i], data + start - (18 - i) * 12, 12);
        rig.project();
        std::memcpy(parts, data + sizeof(head), head.parts * sizeof(Part));
        auto &device = *render.device.Get();
        auto buffer = [&](const void *bytes, UINT length, UINT bind, Ptr<ID3D11Buffer> &out) {
            D3D11_BUFFER_DESC desc{length, D3D11_USAGE_IMMUTABLE, bind, 0, 0, 0};
            D3D11_SUBRESOURCE_DATA init{bytes, 0, 0};
            return SUCCEEDED(device.CreateBuffer(&desc, &init, &out));
        };
        std::vector<Vertex> mesh(head.vertices);
        std::vector<UINT> order(head.indices);
        std::memcpy(mesh.data(), data + start, mesh.size() * sizeof(Vertex));
        std::memcpy(order.data(), data + start + mesh.size() * sizeof(Vertex), order.size() * sizeof(UINT));

        for (unsigned i = 0; i < head.vertices; i++)
            mesh[i].p = rig.posed(mesh[i].p, pose::Rig::sleeve(i), &mesh[i].n);
        for (auto i : order)
            if (i >= head.vertices)
                return false;
        for (auto part : parts)
            if (part.first > head.indices || part.count > head.indices - part.first)
                return false;
        if (!buffer(mesh.data(), UINT(mesh.size() * sizeof(Vertex)), D3D11_BIND_VERTEX_BUFFER, vertices) ||
            !buffer(order.data(), UINT(order.size() * sizeof(UINT)), D3D11_BIND_INDEX_BUFFER, indices))
            return false;
        D3D11_SAMPLER_DESC sd{};
        sd.Filter = D3D11_FILTER_ANISOTROPIC;
        sd.MaxAnisotropy = 8;
        sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
        sd.MaxLOD = D3D11_FLOAT32_MAX;
        if (FAILED(device.CreateSamplerState(&sd, &sampler)))
            return false;
        static const char shader[] = R"(
cbuffer Pose:register(b0){float4 turn;float4 extent;}
struct Out {float4 p:SV_POSITION;float3 n:NORMAL;float2 uv:TEXCOORD;};
float3 rotate(float3 a){return float3(a.x*turn.x+a.z*turn.y,a.y,a.z*turn.x-a.x*turn.y);}
Out VS(float3 p:POSITION,float3 n:NORMAL,float2 uv:TEXCOORD){
 Out o;float3 v=rotate(p);
 v.y-=turn.w*saturate((6-v.y)/58);
 o.p=float4(v.x/extent.x,-(v.y-extent.z)/extent.y,.5-v.z/128,1);
 o.n=rotate(n);o.uv=uv;
 return o;
}
Texture2D skin:register(t0);SamplerState filtering:register(s0);
float4 PS(Out o):SV_TARGET{
 if(turn.z>1.5)return float4(.325,.325,.435,1);
 float3 n=normalize(o.n);
 float3 c=skin.Sample(filtering,o.uv).rgb;
 float cool=smoothstep(.02,.10,c.b-c.r);
 c=lerp(c,dot(c,float3(.21,.72,.07))*float3(.88,.94,1.04),turn.z*cool);
 float k=saturate(dot(n,normalize(float3(-.72,.87,.59))));
 float rim=pow(1-saturate(abs(n.z)),3);
 return float4(c*(.64+.38*k)+float3(.044,.053,.08)*rim,1);
})";
        Ptr<ID3DBlob> vs, ps, error;
        if (FAILED(D3DCompile(shader, sizeof(shader) - 1, nullptr, nullptr, nullptr, "VS", "vs_4_0", 0, 0,
                              &vs, &error)) ||
            FAILED(D3DCompile(shader, sizeof(shader) - 1, nullptr, nullptr, nullptr, "PS", "ps_4_0", 0, 0,
                              &ps, &error)) ||
            FAILED(device.CreateVertexShader(vs->GetBufferPointer(), vs->GetBufferSize(), nullptr,
                                             &vertexShader)) ||
            FAILED(
                device.CreatePixelShader(ps->GetBufferPointer(), ps->GetBufferSize(), nullptr, &pixelShader)))
            return false;
        const D3D11_INPUT_ELEMENT_DESC elements[]{
            {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0}};
        if (FAILED(
                device.CreateInputLayout(elements, 3, vs->GetBufferPointer(), vs->GetBufferSize(), &layout)))
            return false;
        D3D11_BUFFER_DESC uniform{32, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0};
        D3D11_RASTERIZER_DESC fill{};
        fill.FillMode = D3D11_FILL_SOLID;
        fill.CullMode = D3D11_CULL_NONE;
        fill.DepthClipEnable = TRUE;
        D3D11_DEPTH_STENCIL_DESC test{};
        test.DepthEnable = TRUE;
        test.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
        test.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;

        if (FAILED(device.CreateBuffer(&uniform, nullptr, &constants)) ||
            FAILED(device.CreateRasterizerState(&fill, &raster)) ||
            FAILED(device.CreateDepthStencilState(&test, &depthState)))
            return false;
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = width;
        desc.Height = height;
        desc.MipLevels = desc.ArraySize = desc.SampleDesc.Count = 1;
        desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        {
            Ptr<ID3D11Texture2D> texture;
            if (FAILED(device.CreateTexture2D(&desc, nullptr, &texture)) ||
                FAILED(device.CreateRenderTargetView(texture.Get(), nullptr, &target)) ||
                FAILED(device.CreateShaderResourceView(texture.Get(), nullptr, &surface)))
                return false;
        }
        Ptr<ID3D11Texture2D> texture;
        desc.Format = DXGI_FORMAT_D32_FLOAT;
        desc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        if (FAILED(device.CreateTexture2D(&desc, nullptr, &texture)) ||
            FAILED(device.CreateDepthStencilView(texture.Get(), nullptr, &depth)))
            return false;
        context = render.context.Get();
        effect.mesh = this;
        effect.rig = &rig;
        effect.project = [](void *self, float yaw, int style, float lift) -> ImTextureID {
            auto &m = *static_cast<MeshRenderer *>(self);
            m.Draw(yaw, style, lift);
            return reinterpret_cast<ImTextureID>(m.surface.Get());
        };
        return true;
    }

    void Draw(float yaw, int style, float lift) {
        if (previous == yaw && previousLift == lift && previousStyle == style)
            return;
        previous = yaw;
        previousLift = lift;
        previousStyle = style;
        ID3D11ShaderResourceView *none = nullptr;
        context->PSSetShaderResources(0, 1, &none);
        const float view[]{std::cos(yaw), std::sin(yaw), float(style), lift,
                           pose::halfWidth, pose::halfHeight, pose::centerY, 0};
        constexpr float clear[4]{};
        context->ClearRenderTargetView(target.Get(), clear);
        context->ClearDepthStencilView(depth.Get(), D3D11_CLEAR_DEPTH, 1, 0);
        context->OMSetRenderTargets(1, target.GetAddressOf(), depth.Get());
        context->UpdateSubresource(constants.Get(), 0, nullptr, &view, 0, 0);
        const D3D11_VIEWPORT port{0, 0, float(width), float(height), 0, 1};
        context->RSSetViewports(1, &port);
        context->RSSetState(raster.Get());
        context->OMSetDepthStencilState(depthState.Get(), 0);
        context->OMSetBlendState(nullptr, nullptr, ~0u);
        const UINT stride = sizeof(Vertex), offset = 0;
        context->IASetInputLayout(layout.Get());
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context->IASetVertexBuffers(0, 1, vertices.GetAddressOf(), &stride, &offset);
        context->IASetIndexBuffer(indices.Get(), DXGI_FORMAT_R32_UINT, 0);
        context->VSSetShader(vertexShader.Get(), nullptr, 0);
        context->VSSetConstantBuffers(0, 1, constants.GetAddressOf());
        context->PSSetShader(pixelShader.Get(), nullptr, 0);
        context->PSSetConstantBuffers(0, 1, constants.GetAddressOf());

        context->PSSetSamplers(0, 1, sampler.GetAddressOf());
        for (int i = 0; i < 5; i++) {
            context->PSSetShaderResources(0, 1, skins[i].GetAddressOf());
            context->DrawIndexed(parts[i].count, parts[i].first, 0);
        }
        context->OMSetRenderTargets(0, nullptr, nullptr);
    }

  private:
    ID3D11DeviceContext *context = nullptr;
};
} // namespace studio::dx11
