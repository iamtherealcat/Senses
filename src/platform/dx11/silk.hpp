#pragma once
#include "render.hpp"
#include "imgui.h"
#include "../../config/layout.hpp"
#include <d3dcompiler.h>
namespace studio::dx11 {
// The ImGui backend supplies the geometry, scissor and premultiplied target.
class Silk {
 using PS=Microsoft::WRL::ComPtr<ID3D11PixelShader>;
 Render* r=nullptr;
 PS silk,blur;
 Microsoft::WRL::ComPtr<ID3D11Buffer> constants;
 Microsoft::WRL::ComPtr<ID3D11Texture2D> copy;
 Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> snapshot;
 struct Uniform{float time,day,w,h,red,green,blue,mix;};
 struct Pass{Silk* fx{};Uniform u{};bool blur{};} passes[2];
 static void apply(const ImDrawList*,const ImDrawCmd* cmd){
  auto& p=*static_cast<Pass*>(cmd->UserCallbackData);auto& fx=*p.fx;
  auto& r=*fx.r;auto c=r.context.Get();
  if(p.blur){
   Microsoft::WRL::ComPtr<ID3D11Texture2D> back;
   if(FAILED(r.swap->GetBuffer(0,IID_PPV_ARGS(&back))))return;
   D3D11_TEXTURE2D_DESC t{},s{};back->GetDesc(&t);if(fx.copy)fx.copy->GetDesc(&s);
   if(t.Width!=s.Width||t.Height!=s.Height||t.Format!=s.Format){
    fx.snapshot.Reset();fx.copy.Reset();
    t.BindFlags=D3D11_BIND_SHADER_RESOURCE;t.MiscFlags=0;
    if(FAILED(r.device->CreateTexture2D(&t,nullptr,&fx.copy))||FAILED(r.device->CreateShaderResourceView(fx.copy.Get(),nullptr,&fx.snapshot)))return;
   }
   c->OMSetRenderTargets(0,nullptr,nullptr);c->CopyResource(fx.copy.Get(),back.Get());
   c->OMSetRenderTargets(1,r.target.GetAddressOf(),nullptr);
   c->PSSetShaderResources(1,1,fx.snapshot.GetAddressOf());
  }
  c->UpdateSubresource(fx.constants.Get(),0,nullptr,&p.u,0,0);
  c->PSSetConstantBuffers(1,1,fx.constants.GetAddressOf());
  c->PSSetShader(p.blur?fx.blur.Get():fx.silk.Get(),nullptr,0);
 }
 static void restore(const ImDrawList*,const ImDrawCmd* cmd){
  auto& p=*static_cast<Pass*>(cmd->UserCallbackData);
  ID3D11ShaderResourceView* none=nullptr;p.fx->r->context->PSSetShaderResources(1,1,&none);
  ID3D11Buffer* b=nullptr;p.fx->r->context->PSSetConstantBuffers(1,1,&b);
 }
 static void paint(void* self,ImDrawList* dl,float time,float day,float scale,ImU32 accent,float amt){
  auto& fx=*static_cast<Silk*>(self);bool bl=amt>=0;
  auto& p=fx.passes[bl];p={&fx,{time,day,W*scale,H*scale,(accent&255)/255.f,((accent>>8)&255)/255.f,((accent>>16)&255)/255.f,amt},bl};
  dl->AddCallback(apply,&p);
  dl->AddRectFilled({0,0},{float(W),float(H)},0xffffffff,13);
  dl->AddCallback(restore,&p);
  dl->AddCallback(ImDrawCallback_ResetRenderState,nullptr);
 }
public:
 bool setup(Render& render,Effect& e){
  r=&render;
  constexpr char shader[]=R"hlsl(
cbuffer Data:register(b1){float time,day,w,h;float3 accent;float amount;}
Texture2D shot:register(t1);
SamplerState bilinear:register(s0);
struct In{float4 pos:SV_POSITION;float4 col:COLOR0;float2 uv:TEXCOORD0;};
float hash(float2 p){float3 p3=frac(p.xyx*.1031);p3+=dot(p3,p3.yzx+33.33);return frac((p3.x+p3.y)*p3.z);}
float value(float2 p){
 float2 b=floor(p),d=frac(p);d=d*d*(3-2*d);
 return lerp(lerp(hash(b),hash(b+float2(1,0)),d.x),lerp(hash(b+float2(0,1)),hash(b+1),d.x),d.y);
}
float4 main(In i):SV_TARGET{
 float2 uv=i.pos.xy/float2(w,h);float2 p=uv*float2(1.5259,1);
 float t=time*.23;
 float n=value(p*3.2+float2(-t,.45*t))-.5;
 float m=value(p*5.13+float2(.26*t,-t)+n*.7)-.5;
 float l=value(10*p+float2(t,.3*t)+m)-.5;
 float v=p.x*2.72+p.y*2.53+1.18*n+.61*m+.144*l+.046*(value(17*p+.24*t+2*m)-.5)+.20*sin(t+p.y*3.1)+.22*t;
 float d=abs(frac(v+.5)-.5);
 float k=.29+.88*value(p*2.51+float2(-t,t*.5));
 // A softer core and wider falloff follow the original dark silk bands.
 float shine=k*(.405*exp2(-d*d*3970)+.48*exp2(-d*12)+.286*exp2(-d*5))+.075*(1+n);
 float3 tint=lerp(float3(.121,.095,.197),accent*float3(.21,.17,.22),saturate((accent.r-accent.g-.1)*2.5+(.7-accent.b)*1.5));
 float3 dark=float3(.075,.075,.103)+shine*tint;
 float3 light=1-float3(.018,.018,.011)-shine*(.030+float3(max(0,tint.b-tint.r),max(0,tint.b-tint.g),max(0,tint.r-tint.b))*.55);
 float3 c=lerp(dark,light,day)+(hash(floor(i.pos.xy))-.5)*.004;
 return float4(c,i.col.a);
}
float4 frost(In i):SV_TARGET{
 float2 p=i.pos.xy/float2(w,h);float3 c=0;float sum=0;
 [unroll]for(int x=-3;x<=3;x++)[unroll]for(int y=-3;y<=3;y++){
  float a=exp2(-.23*(x*x+y*y));sum+=a;
  c+=shot.Sample(bilinear,saturate(p+float2(x,y)*.0039*amount*float2(.68,1))).rgb*a;
 }
 return float4(c/sum*lerp(.70,.646,day),amount*i.col.a);
}
)hlsl";
  auto compile=[&](const char* entry,PS& ps){
   Microsoft::WRL::ComPtr<ID3DBlob> result,err;
   auto hr=D3DCompile(shader,sizeof(shader)-1,"silk",nullptr,nullptr,entry,"ps_4_0",D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&result,&err);
   if(FAILED(hr)&&err)fprintf(stderr,"%s",static_cast<char*>(err->GetBufferPointer()));
   return SUCCEEDED(hr)&&SUCCEEDED(r->device->CreatePixelShader(result->GetBufferPointer(),result->GetBufferSize(),nullptr,&ps));
  };
  D3D11_BUFFER_DESC b{};b.ByteWidth=sizeof(Uniform);b.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
  if(!compile("main",silk)||!compile("frost",blur)||FAILED(r->device->CreateBuffer(&b,nullptr,&constants)))return false;
  e.user=this;e.draw=paint;return true;
 }
};
}
