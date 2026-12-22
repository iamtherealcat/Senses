#pragma once
#include "imgui.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include "../config/layout.hpp"

namespace studio {
using V=ImVec2;
using C=ImU32;
using Fonts=std::array<ImFont*,6>;
constexpr C rgb(unsigned x){return IM_COL32(x>>16,x>>8&255,x&255,255);}
constexpr C white=0xffffffff,black=0xff000000,lavender=rgb(0xe8ccff);
constexpr float pi=3.14159265f;
inline float sat(float x){return std::clamp(x,0.f,1.f);}
inline float smooth(float x){x=sat(x);return x*x*(3-2*x);}
inline float lerp(float a,float b,float t){return a+(b-a)*t;}
inline C fade(C c,float a){return (c&0xffffff)|(C((c>>24)*sat(a)+.5f)<<24);}
inline C mix(C a,C b,float u){
 auto ch=[&](int n){return int(lerp(float((a>>n)&255),float((b>>n)&255),sat(u))+.5f);};
 return IM_COL32(ch(0),ch(8),ch(16),ch(24));
}
inline std::string number(float v,int dec=0){char buf[32];snprintf(buf,sizeof buf,"%.*f",dec,v);return buf;}
enum Symbol { Skull=0xf54c,Target=0xf140,Place=0xf3c5,Pen=0xf303,Folder=0xf07b,Key=0xf11c,Gear=0xf013,
 Warn=0xf071,Search=0xf002,Plus=0xf067,Play=0xf04b,Trash=0xf2ed,Save=0xf0c7,Terminal=0xf120,Check=0xf00c,
 Clock=0xf017,Arrow=0xf063,Close=0xf00d,Paint=0xf043,Infinity=0xf534};
struct Surface{
 Fonts fonts;
 Effect effect;
 ImDrawList* dl{};
 float time=0,dt=.016f,anim=.016f,light=0,alpha=1,zoom=1,framebuffer=1;
 V mouse;
 bool click=false,down=false,can=true,drag=false,mini=false,close=false;
 int actions=0;
 C accent=lavender;
 float chase(float& value,float target,float rate=18){
  value+=(target-value)*(1-expf(-std::min(.12f,anim)*rate));
  if(fabsf(value-target)<.00025f)value=target;
  return value;
 }
 C pair(C a,C b)const{return mix(a,b,light);}
 C ink()const{return pair(rgb(0xf4f3fc),rgb(0x181725));}
 C mute()const{return pair(rgb(0xafaebd),rgb(0x5c6071));}
 C plate()const{return pair(rgb(0x23232f),rgb(0xeff0f6));}
 C dim()const{return pair(rgb(0x818196),rgb(0x8c90a0));}
 C glyph()const{return pair(rgb(0x343444),rgb(0xd4d8e5));}
 C al(C c)const{return fade(c,alpha);}
 bool over(float x,float y,float w,float h)const{return mouse.x>=x&&mouse.y>=y&&mouse.x<x+w&&mouse.y<y+h;}
 bool hot(float x,float y,float w,float h)const{return can&&over(x,y,w,h);}
 bool tap(float x,float y,float w,float h){if(click&&hot(x,y,w,h)){click=false;actions++;return true;}return false;}
 void rect(float x,float y,float w,float h,C c,float r=0){if(w>0&&h>0)dl->AddRectFilled({x,y},{x+w,y+h},al(c),r);}
 void edge(float x,float y,float w,float h,C c,float r=0,float thick=1){dl->AddRect({x,y},{x+w,y+h},al(c),r,0,thick);}
 void dot(float x,float y,float r,C c){dl->AddCircleFilled({x,y},r,al(c),24);}
 void line(float x,float y,float xx,float yy,C c,float t=1){dl->AddLine({x,y},{xx,yy},al(c),t);}
 void clip(float x,float y,float w,float h){dl->PushClipRect({x,y},{x+w,y+h},true);}
 void pop(){dl->PopClipRect();}
 float factor(int f){return f==4?1.045f:f==3?1.13f:1.19f;}
 float width(const char* txt,float size,int f=1){return fonts[f]->CalcTextSizeA(size*factor(f),9999,0,txt).x;}
 void text(float x,float y,const char* s,float size,C c,float align=0,int font=-1){
  int f=font>=0?font:(size>=19?3:size>16?2:size>14?1:0);
  float shift=align==0?0:width(s,size,f)*align;
  size*=factor(f);
  dl->AddText(fonts[f],size,{roundf(x-shift),roundf(y-size*.5f)-1},al(c),s);
 }
 void icon(float x,float y,int code,float z,C c,C low=0){
  int start=dl->VtxBuffer.Size;
  if(code==Skull){
   C hole=pair(rgb(0x382a4c),rgb(0x575671));
   if(z<23)hole=(c&255)<60?accent:plate();
   dot(x,y-z*.078f,z*.436f,c);
   rect(x-z*.39f,y-z*.015f,z*.78f,z*.39f,c,z*.12f);
   rect(x-z*.19f,y+z*.21f,z*.38f,z*.31f,c,z*.09f);
   if(low)for(int j=start;j<dl->VtxBuffer.Size;j++){
    auto& p=dl->VtxBuffer[j];p.col=(p.col&0xff000000)|(mix(c,low,(p.pos.y-y)/z+.5f)&0xffffff);
   }
   for(float k:{-1.f,1.f})dot(x+k*.174f*z,y+.077f*z,.126f*z,hole);
   dl->AddTriangleFilled({x,y+.145f*z},{x+.062f*z,y+.26f*z},{x-.062f*z,y+.26f*z},al(hole));return;
  }else if(code==Target){
   if(z>22){
    for(float r:{.452f,.269f})dl->AddCircle({x,y},r*z,al(c),40,z*.082f);
    dot(x,y,.096f*z,c);
   }else for(float r:{.46f,.30f,.14f})dl->AddCircle({x,y},r*z,al(c),32,z*.074f);
  }else if(code==Pen){
   dl->AddTriangleFilled({x-z*.47f,y+z*.45f},{x-z*.405f,y+z*.18f},{x-z*.20f,y+z*.39f},al(c));
   line(x-z*.31f,y+z*.29f,x+z*.246f,y-z*.29f,c,z*.255f);
   line(x+z*.34f,y-z*.39f,x+z*.42f,y-z*.47f,c,z*.21f);
   rect(x+.04f*z,y+.30f*z,z*.42f,z*.12f,c,1);
  }else if(code==Folder){
   rect(x-z*.46f,y-z*.36f,z*.48f,z*.36f,c,.12f*z);
   rect(x-z*.48f,y-z*.29f,z*.96f,z*.69f,c,.14f*z);
   
  }else if(code==Place){
   const float top=y-z*.113f;
   dl->PathArcTo({x,top},.319f*z,.75f*pi,2.25f*pi,28);
   dl->PathBezierCubicCurveTo({x+.13f*z,y+.224f*z},{x+.045f*z,y+.295f*z},{x,y+.295f*z});
   dl->PathBezierCubicCurveTo({x-.045f*z,y+.295f*z},{x-.13f*z,y+.224f*z},{x-.226f*z,y+.113f*z});
   dl->PathFillConvex(al(c));
   dl->PathArcTo({x,y-.035f*z},.417f*z,.115f*pi,.885f*pi,28);
   dl->PathStroke(al(c),0,.118f*z);
   for(float d:{-1.f,1.f})dot(x+d*z*.390f,y+.112f*z,.059f*z,c);
  }else if(code==Search){
   dl->AddCircle({x-1.6f,y-1.6f},z*.34f,al(c),24,1.4f);
   line(x+.15f*z,y+.15f*z,x+.4f*z,y+.4f*z,c,1.55f);
  }else if(code==Key){
   for(int a=-2;a<=2;a++)for(int b=-1;b<1;b++)dot(x+a*3.4f,y+b*4+1,1,c);
   rect(x-7,y+5,14,1.6f,c,1);
  }else if(code==Paint){
   dl->AddCircle({x,y},z*.38f,al(c),24,1.3f);
   dl->PathArcTo({x,y},z*.26f,.75f*pi,1.75f*pi,14);dl->PathFillConvex(al(c));
  }else{
   char s[4]={char(224|(code>>12)),char(128|((code>>6)&63)),char(128|(code&63)),0};
   text(x,y,s,z,c,.5f,4);
  }
  if(low)for(int j=start;j<dl->VtxBuffer.Size;j++){
   auto& v=dl->VtxBuffer[j];v.col=(v.col&0xff000000)|(mix(c,low,(v.pos.y-y)/z+.5f)&0xffffff);
  }
  if(code==Place)dot(x,y-z*.118f,.098f*z,z>22?pair(rgb(0x2c4553),rgb(0x4c5565)):((c&255)<60?accent:plate()));
  if(code==Folder)rect(x-z*.24f,y-z*.073f,z*.48f,z*.09f,pair(rgb(0x252534),white),2);
 }
 void chevron(float x,float y,float f,C c){line(x-4,y-f*2,x,y+f*2,c,1.5f);line(x,y+f*2,x+4,y-f*2,c,1.5f);}
 void shadow(float x,float y,float w,float h,float r,float a=.3f){
  for(int j=1;j<=10;j++){float b=j*1.65f;rect(x-b,y-b+2,w+b*2,h+b*2,fade(black,a*(11-j)/60),r+b);}
 }
};
}
