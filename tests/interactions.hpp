#pragma once
#include "../src/ui/screen.hpp"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
namespace tests {
using namespace studio;
// Exercise real ImGui text, focus, key and mouse events on a separate local store.
inline int interactions(Fonts fonts,Effect effect){
 Screen m(fonts);m.effect=effect;
 const std::filesystem::path home=std::filesystem::path("work")/"offline";
 m.store.home=home;
 auto& io=ImGui::GetIO();
 auto frame=[&](int x=400,int y=102,bool press=false,const char* text=nullptr,ImGuiKey key=ImGuiKey_None,float wheel=0){
  ImGui_ImplDX11_NewFrame();ImGui_ImplWin32_NewFrame();
  io.ClearEventsQueue();io.AddFocusEvent(true);io.DeltaTime=1.f/60;
  io.AddMousePosEvent(float(x),float(y));io.AddMouseButtonEvent(0,press);
  if(wheel!=0)io.AddMouseWheelEvent(0,wheel);
  if(text)io.AddInputCharactersUTF8(text);
  if(key!=ImGuiKey_None)io.AddKeyEvent(key,true);
  ImGui::NewFrame();m.draw();ImGui::Render();
 };
 auto click=[&](int x,int y){frame(x,y,true);frame(x,y);};
 auto key=[&](ImGuiKey k){
  frame(400,102,false,nullptr,k);
  ImGui_ImplDX11_NewFrame();ImGui_ImplWin32_NewFrame();
  io.ClearEventsQueue();io.AddKeyEvent(k,false);io.DeltaTime=1.f/60;
  ImGui::NewFrame();m.draw();ImGui::Render();
 };
 auto rest=[&](){for(int i=0;i<32;i++)frame();};
 rest();click(774,55);frame(771,55,false,"smooth");
 if(strcmp(m.search[General],"smooth"))return 201;
 click(901,57);if(*m.search[General])return 202;
 key(ImGuiKey_F2);key(ImGuiKey_F3);rest();
 if(m.tab!=Movement||m.page<.99f)return 203;
 click(555,209);key(ImGuiKey_K);rest();key(ImGuiKey_K);
 if(m.cfg.key[Hop]!=ImGuiKey_K||!m.cfg.enabled[Hop])return 204;
 click(482,57);key(ImGuiKey_J);rest();key(ImGuiKey_J);
 if(!m.cfg.master[Movement])return 205;
 key(ImGuiKey_F5);rest();click(743,55);frame(742,55,false,"First preset");click(635,55);
 if(m.store.projects.size()!=1)return 206;
 m.cfg.enabled[Hop]=false;click(950,174);
 if(!m.cfg.enabled[Hop])return 207;
 key(ImGuiKey_F4);rest();click(759,56);frame(760,56,false,"Sample script");click(632,53);
 click(314,167);frame(310,167,false,"print(\"local preview\")");
 click(1107,334);click(1110,180);
 if(!m.console||m.result!="local preview")return 208;
 Store disk;disk.init(home);
 if(disk.projects.size()!=1||!disk.projects[0].data.enabled[Hop]||disk.scripts.size()!=1||
    strcmp(disk.scripts[0].body,"print(\"local preview\")"))return 209;
 std::string longText;
 for(int line=0;line<45;line++)longText+="line\n";
 click(310,167);frame(310,167,false,longText.c_str());rest();
 if(m.editorOffset<200)return 234;
 click(1110,668);
 if(!m.store.scripts.empty()||*m.code)return 210;
 key(ImGuiKey_F5);rest();click(1118,174);if(!m.store.projects.empty())return 211;
 Store cleared;cleared.init(home);
 if(!cleared.projects.empty()||!cleared.scripts.empty())return 212;
 key(ImGuiKey_F1);rest();
 // A single wheel tick between linked columns is handled exactly once.
 frame(646,357,false,nullptr,ImGuiKey_None,-1);
 if(m.to[0]!=100||m.scroll[0]<10||m.scroll[0]>25)return 235;
 rest();if(fabsf(m.scroll[0]-100)>.1f)return 236;
 frame(817,357,false,nullptr,ImGuiKey_None,1);rest();
 if(fabsf(m.scroll[0])>.1f)return 237;
 click(1135,56);rest();click(1074,110);rest();
 if(!m.popup||m.open!=Palette||!m.settings)return 213;
 key(ImGuiKey_Escape);rest();if(!m.settings||m.popup||m.close)return 214;
 key(ImGuiKey_Escape);rest();if(m.settings||m.close)return 215;
 click(60,490);rest();if(m.tab!=Visuals)return 216;
 // Check the narrow name target separately from the drag area of the agent.
 if(!effect.rig||!effect.project||m.drawnStyle!=0||m.drawnModel!=0)return 223;
 frame(909,225);frame(909,225,true);
 if(m.dragIndex!=2||m.modelDrag)return 224;
 frame(1040,365,true);frame(1040,365);rest();
 if(m.cfg.side[2]!=1||m.dragIndex>=0||fabsf(m.angle)>.001f)return 225;
 click(575,304);rest();
 if(!m.cfg.enabled[Bones])return 226;
 // The initial pointer position belongs to the press, not to the first rotation.
 frame(870,452,true);
 if(!m.modelDrag||fabsf(m.pitch)>.001f)return 229;
 frame(960,452,true);frame(960,452);rest();
 if(m.modelDrag||fabsf(m.angle-pi/2)>.01f)return 227;
 click(1132,153);rest();click(1030,445);rest();
 if(m.cfg.side[2]!=0||fabsf(m.angle)>.01f)return 228;
 click(730,617);rest();
 // One-frame press and release should commit the color without a drag.
 click(546,306);rest();
 if(!m.popup||m.open!=Palette||m.chosen!=Bones)return 230;
 click(int(m.fx)+86,int(m.fy)+74);
 if((m.cfg.color[Bones]&0xffffff)!=0x0000ff)return 231;
 key(ImGuiKey_Escape);rest();
 for(int side:{0,2}){
  for(int n=0;n<6;n++){m.cfg.side[n]=side;m.cfg.enabled[Health+n]=true;}
  rest();
  for(int n=2;n<6;n++){
   if(m.oy[n]<190||m.oy[n]>730)return 232;
   for(int j=2;j<n;j++)
    if(fabsf(m.oy[n]-m.oy[j])<24&&fabsf(m.ox[n]-m.ox[j])<80)return 233;
  }
 }
 click(1132,153);rest();click(1030,445);rest();click(730,617);rest();
 key(ImGuiKey_Insert);if(!m.mini)return 217;
 key(ImGuiKey_Escape);return m.close?0:218;
}
}
