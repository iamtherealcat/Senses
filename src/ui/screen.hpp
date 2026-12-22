#pragma once
#include "../widgets/controls.hpp"
#include "../config/profiles.hpp"
#include "figure.hpp"
namespace studio{
struct Screen:Widgets{
 Settings cfg;
 Store store;
 Figure model;
 int tab=General,wanted=General,chosen=0,sel=-1;
 float themeProgress=0,themeFrom=0;
 bool themeTarget=false;
 float lengths[6]{},modelFade=1,grabX=0,grabAngle=0,filteredYaw=0;
 float tagAlpha[6]{},tagHover[6]{},dropEdge[4]{};
 int drawnModel=0,drawnStyle=0;
 float scrollSpeed[7]{},limits[7]{},thumbGrab=0,editorOffset=0;
 float scriptScroll=0,page=1,spin=0,goal=0,scroll[7]{},to[7]{},fold[8]{},drawer=0,veil=0;
 bool settings=false,popup=false,console=false,editing=false,modelDrag=false;
 Popup open=None;
 float fx=0,fy=0,angle=0,pitch=0,output=0,notice=0,confirm=0;
 float hsv[4]{},swatch[17][12]{},ox[6]{},oy[6]{};
 int dragIndex=-1,mode=0;
 C saved=0;
 char search[5][96]{},code[8192]{},hex[20]{};
 std::string result,toast;
 explicit Screen(Fonts f){fonts=f;}
 void draw();
 void nav();
 void header();
 void select(int id,int direction=0);
 void panel(int idx,float x,float y,float w,float h);
 void card(int id,float x,float y,float w);
 void preview();
 void script();
 void configs();
 void modals();
 void palette();
 void stage(Popup p,int id,float x=0,float y=0);
 void notify(const char* msg){toast=msg;notice=1.6f;}
 void field(const char* id,char* buf,size_t cap,float x,float y,float w,float h,const char* hint,bool multi=false);

};
}

