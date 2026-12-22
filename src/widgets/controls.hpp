#pragma once
#include "draw.hpp"
namespace studio {
struct Widgets:Surface{
 float hover[256]{},on[256]{},position[256]{},pressed[256]{};
 int held=-1;
 bool fresh=true;
 float pulse(float& t,float v,float rate=17){if(fresh)t=v;return chase(t,v,rate);}
 bool button(int id,float x,float y,float w,float h,int ico,const char* label=nullptr,bool sel=false,int sz=18,C tint=0){
  bool b=hot(x,y,w,h);
  float q=pulse(hover[id],b?1.f:0.f),v=pulse(on[id],sel?1.f:0.f);
  float u=chase(pressed[id],b&&down?1.6f:0.f,b&&down?42.f:21.f);
  C c=tint?tint:accent;
  rect(x+u,y+u,w-2*u,h-2*u,mix(mix(plate(),pair(rgb(0x3c3948),rgb(0xe5e6f0)),q),c,.18f*v),std::min(10.f,h*.24f));
  edge(x,y,w,h,fade(c,.27f*q+.17f*v),std::min(10.f,h*.24f));
  if(ico)icon(x+w*.5f,y+h*.5f,ico,float(sz)-u,mix(ink(),pair(c,rgb(0x67508a)),std::max(q,v)));
  if(label)text(x+w*.5f,y+h*.5f,label,float(sz),ink(),.5f);
  return tap(x,y,w,h);
 }
 void toggle(float x,float y,float k,float h,bool star=true,bool master=true){
  rect(x,y-8.5f,36,17,mix(pair(rgb(0x333346),rgb(0xdfe1ea)),rgb(0x503b7a),k),8.5f);
  if(k>.01f){
   rect(x+2,y-7,33,14,fade(rgb(0x8257e6),.2f*k),7);
   if(star)for(int j=0;j<7;j++)dot(x+4+fmodf(j*7.7f+time*3,26),y+sinf(j*5.13f)*5,.72f,fade(white,(.24f+.21f*sinf(time*3+j))*k));
   edge(x,y-8.5f,36,17,fade(accent,k*.2f),8.5f);
  }
  dot(x+10+k*16,y,10+h*.48f,mix(pair(rgb(0x565671),rgb(0xc0c4d2)),master?accent:mix(rgb(0x434359),accent,.44f),k));
 }
 void rail(float x,float y,float w,float k,int id){
  float t=x+w*k;
  float grab=chase(pressed[id],held==id?1.f:0.f,25);
  rect(x,y-11,w,22,pair(rgb(0x383849),rgb(0xc0c4d2)),11);
  if(k>0){
   clip(x,y-12,w*k,24);
   rect(x,y-11,w,22,rgb(0x3c2965),11);
   int n=std::max(1,int(k*w/3)+1);
   clip(x+1,y-10,w-2,20);
   for(int j=0;j<n;j++){
    float q=float(j)/n;
    float a=sat(.10f+q*.5f+.21f*sinf(9*q+time*1.7f)+.12f*sinf(q*16-time*1.42f));
    float tint=accent==lavender?0.f:.67f;
    float q0=std::max(0.f,10.f-3.f*j);
    float h0=sqrtf(100.f-q0*q0);
    float q1=float(j+1)/n;
    float a1=sat(.10f+q1*.5f+.21f*sinf(9*q1+time*1.7f)+.12f*sinf(q1*16-time*1.42f));
    auto fill=mix(rgb(0xa367ed),accent,tint);
    dl->AddRectFilledMultiColor({x+j*3.f,y-h0},{x+j*3.f+3,y+h0},
     al(fade(fill,a)),al(fade(fill,a1)),al(fade(fill,a1)),al(fade(fill,a)));
   }
   for(int j=0;j<45;j++){
    float f=fmodf(float(j)*.618034f+id*.239f+time*(.05f+.013f*(j%4)),1.f);
    float xx=x+4+f*std::max(1.f,k*w-5),yy=y+8.8f*sinf(j*71.127f+time*.71f);
    float a=(.50f+.48f*sinf(time*(1+j%4)+j*8.15f))*sat(k*4)*sat((xx-x-4)/8)*sat((t-xx)/5);
    if(!(j%13)){
     line(xx-4,yy,xx+4,yy,fade(white,a*.8f));line(xx,yy-3,xx,yy+3,fade(white,a));
    }
    dot(xx,yy,j%7?.85f:1.55f,fade(white,a*(j%7?.55f:1)));
   }
   pop();pop();
  }
  edge(x,y-11,w,22,pair(rgb(0x575568),rgb(0xbabccc)),11);
  for(int i=0;i<5;i++)if(i*.185f+.036f>k)dot(x+w*(i*.185f+.036f),y,1.3f,fade(white,.47f));
  icon(x+w-16,y,Infinity,15,fade(white,.58f*(1-smooth((k-.76f)/.22f))));
  if(grab>.001f)dot(t,y,15+2*grab,fade(accent,.16f*grab));
  dot(t,y,13+grab,mix(pair(rgb(0xeae6f3),white),white,grab*.63f));
  C grip=rgb(0x8782a6);
  if(k>.91f)icon(t,y,Infinity,15,grip);
  else if(k>.8f){for(int i=-4;i<=4;i++)rect(t+i,y-5+abs(i),1,float(11-2*abs(i)),grip);}
  else for(int i=0;i<1+int(k*6);i++){float a=3+i;rect(t-1.6f*int(k*6)+3.2f*i-1,y-a,2.4f,2*a,grip,1);}
 }
};
}
