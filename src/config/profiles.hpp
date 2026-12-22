#pragma once
#include "../widgets/draw.hpp"
#include <filesystem>
#include <fstream>
#include <cstdint>
namespace studio{
struct Settings{
 bool enabled[OptionCount]{};
 bool master[5]{};
 bool collapsed[8]{};
 int pageKey[5]{},key[OptionCount]{},mask=0,model=0,uniform=0;
 int side[6]{2,2,0,2,3,1};
 float val[OptionCount]{};
 C color[OptionCount]{};
 Settings(){
  for(int i=0;i<OptionCount;i++){color[i]=lavender;val[i]=50;}
  for(int i:{Box,Health,Armor,Player,Distance,Weapon,Accent})enabled[i]=true;
  val[Size]=100;val[Speed]=1;val[Life]=86;val[Shield]=64;
  color[Health]=rgb(0x56c2b5);color[Armor]=rgb(0x639eff);color[Player]=color[Distance]=color[Box]=rgb(0xe4ddff);
  color[Weapon]=rgb(0xe9c78e);color[Identifier]=rgb(0xa6c5ff);
 }
};
struct Project{char name[48]{};Settings data;};
struct Script{char name[48]{};char body[8192]{};};
struct Store{
 std::filesystem::path home;
 std::vector<Project> projects;
 std::vector<Script> scripts;
 template<class T> void load(const char* file,std::vector<T>& dst){
  if(home.empty())return;
  std::ifstream in(home/file,std::ios::binary);
  std::string magic;size_t bytes=0,count=0;
  if(!(in>>magic>>bytes>>count)||magic!="SENSES1"||bytes!=sizeof(T)||count>64||in.get()!='\n')return;
  std::vector<T> buf(count);
  if(!in.read(reinterpret_cast<char*>(buf.data()),bytes*count))return;
  for(auto& d:buf){
   d.name[47]=0;
   if constexpr(std::is_same_v<T,Script>)d.body[8191]=0;
   else{
    auto& q=d.data;
    if(q.model<0||q.model>2||q.uniform<0||q.uniform>1)return;
    for(int s:q.side)if(s<0||s>3)return;
    for(float a:q.val)if(!std::isfinite(a)||a<0||a>170)return;
    for(int k:q.pageKey)if(k!=0&&(k<ImGuiKey_NamedKey_BEGIN||k>=ImGuiKey_MouseLeft))return;
    for(int k:q.key)if(k!=0&&(k<ImGuiKey_NamedKey_BEGIN||k>=ImGuiKey_NamedKey_END))return;
   }
  }
  dst=std::move(buf);
 }
 template<class T>bool save(const char* file,const std::vector<T>& src){
  if(home.empty())return true;
  std::error_code ec;std::filesystem::create_directories(home,ec);if(ec)return false;
  auto path=home/file;auto tmp=path;tmp+=".tmp";
  std::ofstream out(tmp,std::ios::binary);out<<"SENSES1 "<<sizeof(T)<<' '<<src.size()<<'\n';
  out.write(reinterpret_cast<const char*>(src.data()),sizeof(T)*src.size());out.close();if(!out)return false;
  std::filesystem::rename(tmp,path,ec);return !ec;
 }
 void init(std::filesystem::path dir){home=dir;load("profiles.bin",projects);load("scripts.bin",scripts);}
};
}
