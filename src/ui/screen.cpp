#include "screen.hpp"
#include "imgui_internal.h"
#include <cctype>
#include <sstream>
namespace studio{
namespace {
struct Info{int icon;const char* label;const char* help;int type=0;};
constexpr Info specs[]={
 {Warn,"Enable Aimbot","Main aiming controls"},{Warn,"Silent aimbot","Silent aiming mode"},
 {Target,"Field of view","Width of the selection area",1},{Gear,"Automatic resolver","Automatic orientation settings"},
 {Gear,"Enable NoRecoil","Recoil compensation"},{Target,"Recoil FOV","Compensation angle",1},
 {Warn,"Enable TriggerBot","Automatic trigger controls"},{Place,"Hitboxes","Select one or more regions",2},
 {Search,"Only zoom","Limit to the scoped view"},{Target,"Hitchance","Minimum probability",1},{Gear,"Delay before shot","Trigger response time",1},
 {Target,"Player box","Frame the model with corner markers"},{Skull,"Skeleton","Trace the moving joints"},
 {Plus,"Health bar","Drag the health gauge to any edge"},{Gear,"Armor bar","Drag the armor gauge to any edge"},
 {Place,"Player name","Drag the name to reposition it"},{Search,"Distance","Show the distance label"},
 {Key,"Weapon","Show the equipment label"},{Pen,"Player ID","Show the player identifier"},
 {Plus,"Preview health","Health shown on the model",1},{Gear,"Preview armor","Armor shown on the model",1},
 {Place,"BunnyHop","Repeated jump input"},{Place,"Edge Jump","Jump at a ledge"},{Place,"Ladder edge jump","Jump when leaving a ladder"},
 {Key,"Jump bug","Landing jump timing"},{Place,"Edge bug","Edge contact indicator"},{Key,"Auto crouch","Automatic crouch input"},
 {Skull,"KnifeBot","Melee controls"},{Skull,"ZeusBot","Zeus controls"},{Target,"Override FOV","Custom camera angle",1},
 {Paint,"Accent color","Highlight color for active controls"},{Search,"Zooming in on the interface","Menu and text scale in percent",1},
 {Clock,"Speed animation","Motion speed across the menu",1},{Pen,"Watermark","Show the interface label"},
 {Place,"Spectator list","Show current spectators"},{Paint,"Light theme","Use the lighter color palette"},
 {Gear,"Smooth","Gradual movement correction",1},{Gear,"RCS Mode","Recoil control mode"}
};
static_assert(std::size(specs)==OptionCount);
const char* titles[]={"General","Visuals","Movement","Scripts","Configuration"};
const char* details[]={"RCS, FOV, Smooth, Autofire","Player & World ESP","BunnyHop, Strafe Helper","Lua editor and local scripts","Create, load and delete configs"};
const char* regions[]={"Head","Neck","Body","Arms","Pelvis"};
constexpr int pic[]={Skull,Target,Place,Pen,Folder};
constexpr C colors[]={rgb(0xe4c6ff),rgb(0x9eceff),rgb(0x95eadb),rgb(0xffad98),rgb(0xffd690)};
constexpr C darks[]={rgb(0x8e55ee),rgb(0x5092fd),rgb(0x0dcacc),rgb(0xff6a99),rgb(0xff9b27)};
constexpr C plates[]={rgb(0x4f4564),rgb(0x394d69),rgb(0x334f5c),rgb(0x594652),rgb(0x675342)};
bool matches(const char* txt,const char* q){
 auto lower=[](std::string t){for(char& c:t)c=char(tolower(static_cast<unsigned char>(c)));return t;};
 return lower(txt).find(lower(q))!=std::string::npos;
}
float cardHeight(int id){return specs[id].type==1?117.f:specs[id].type==2?135.f:86.f;}
}
void Screen::field(const char* id,char* buf,size_t cap,float x,float y,float w,float h,const char* hint,bool multi){
 if(!can){
  clip(x,y,w,h);
  if(multi)dl->AddText(fonts[5],18,{x,y+2-editorOffset},al(ink()),buf);
  else text(x+1,y+12,buf[0]?buf:hint,16,buf[0]?ink():mute());
  pop();return;
 }
 ImGui::SetCursorScreenPos({x,y});
 ImGui::SetNextItemWidth(w);
 ImGui::PushStyleColor(ImGuiCol_Text,al(ink()));ImGui::PushStyleColor(ImGuiCol_TextDisabled,al(mute()));
 for(auto c:{ImGuiCol_FrameBg,ImGuiCol_FrameBgHovered,ImGuiCol_FrameBgActive,ImGuiCol_ChildBg})ImGui::PushStyleColor(c,0u);
 ImGui::PushStyleVar(ImGuiStyleVar_FramePadding,{0,2});
 ImGui::PushFont(fonts[multi?5:1]);
 bool enter=false;
 if(multi){
  // Read the actual multiline child after caret-follow and wheel scrolling.
  ImGuiID childID=ImGui::GetID(id);
  ImGui::InputTextMultiline(id,buf,cap,{w,h},ImGuiInputTextFlags_AllowTabInput);
  for(auto* child:ImGui::GetCurrentWindow()->DC.ChildWindows)
   if(child->ChildId==childID){editorOffset=child->Scroll.y;break;}
 }
 else enter=ImGui::InputTextWithHint(id,hint,buf,cap,ImGuiInputTextFlags_EnterReturnsTrue);
 if(enter&&tab>=Scripts&&id[2]=='s')editing=true;
 float focus=chase(on[multi?158:150+tab],ImGui::IsItemActive()?1.f:0.f,24);
 if(focus>.002f)line(x,y+h-1,x+w*smooth(focus),y+h-1,fade(accent,.72f*focus),1.3f);
 ImGui::PopFont();ImGui::PopStyleVar();ImGui::PopStyleColor(6);
}
void Screen::select(int id,int direction){
 if(id==wanted)return;
 int d=direction?direction:(id-wanted+7)%5-2;
 goal+=d;wanted=id;actions++;held=-1;dragIndex=-1;modelDrag=false;
}
void Screen::nav(){
 auto& io=ImGui::GetIO();
 if(can&&mouse.x<126&&mouse.x>=0&&!io.KeyCtrl&&io.MouseWheel!=0){
  int delta=io.MouseWheel>0?-1:1;
  select((wanted+delta+5)%5,delta);
 }
 chase(spin,goal,16.0f);
 int base=int(floorf(spin));
 for(int j=base-2;j<=base+3;j++){
  float d=j-spin,a=fabsf(d);if(a>=2.64f)continue;
  int i=(j%5+5)%5;
  float u=smooth(1-a),v=smooth(2-a);
  float cy=386+d*90+std::clamp(d,-1.f,1.f)*16;
  bool active=hot(16,cy-43,88,86);
  float hv=pulse(hover[130+i],active?1.f:0.f,20);
  float size=46+10*v+26*u+4*hv;
  float was=alpha;alpha*=1-smooth((a-2)/.64f);
  C c=colors[i],b=darks[i];
  shadow(60-size/2,cy-size/2,size,size,size*.24f,.09f+u*.16f);
  float x=60-size/2,y=cy-size/2,r=size*.23f;
  C face=mix(pair(rgb(0x232332),rgb(0xf1f1f7)),plates[i],u);
  rect(x,y,size,size,fade(mix(face,c,hv*.065f),.51f+.4f*v),r);
  edge(x,y,size,size,fade(c,u*.45f+hv*.18f),r,1.15f);
  edge(x+1.6f,y+1.6f,size-3.2f,size-3.2f,fade(c,.077f*u),r-1.6f);
  // Soft colored light sits behind the original vector silhouette.
  if(u>.02f)for(int k=0;k<6;k++)
   dot(60,cy,31.f-k*3,fade(b,.019f*u*(1-.5f*light)));
  float amt=sat(u+hv*.45f);
  icon(60,cy,pic[i],(pic[i]==Place?34.f:31.f)+9*u+hv,mix(pair(rgb(0x808090),rgb(0x777a88)),mix(c,white,.47f),amt),mix(pair(rgb(0x727280),rgb(0x555666)),b,amt));
  if(active&&tap(16,cy-43,88,86))select(i);
  alpha=was;
 }
}
void Screen::header(){
 float a=alpha;alpha*=smooth(page);
 text(149,43,titles[tab],20,ink());
 text(149,72,details[tab],14.5f,mute());
 alpha=a;
 if(cfg.pageKey[tab])text(481,57,ImGui::GetKeyName(ImGuiKey(cfg.pageKey[tab])),13,mute(),.5f);
 else icon(483,57,Key,17,mute());
 float v=pulse(on[60],cfg.master[tab]?1.f:0.f);
 toggle(513,57,v,0);
 if(tap(502,37,56,40))cfg.master[tab]=!cfg.master[tab];
 if(tap(468,38,33,40))stage(Binding,OptionCount+tab,453,81);
 if(tab>=Scripts&&button(61,608,33,48,48,Plus))editing=true;
 rect(671,33,249,48,plate(),10);
 if(tab<Scripts){icon(695,57,Search,18,mute());
  if(search[tab][0])icon(901,57,Close,13,mute());
 }else icon(897,57,Pen,16,ink());
 ImGui::PushID(tab);
 field("##search",search[tab],sizeof(search[tab]),tab>=Scripts?686.f:721.f,46,tab>=Scripts?182.f:162.f,23,
       tab==Scripts?"Create a script":tab==Configs?"Create a config":"Search settings");
 ImGui::PopID();
 if(tab<Scripts&&search[tab][0]&&tap(886,34,32,46))search[tab][0]=0;
 rect(935,33,165,48,plate(),10);
 text(949,57,tab==Visuals?"Preview":tab==Scripts?"Executor":"General",16,ink());
 chevron(1079,57,1-2*pulse(on[62],open==Sections&&popup?1.f:0.f),mute());
 if(tap(935,33,165,48))stage(Sections,0,935,86);
 if(button(63,1115,33,48,48,Gear,nullptr,false,20))settings=true;
 if(tap(0,0,461,100)||(tab<Scripts&&tap(562,26,92,55))||tap(461,0,W-461,25))drag=true;
}
void Screen::stage(Popup p,int id,float x,float y){
 open=p;chosen=id;fx=x;fy=y;popup=true;veil=0;held=-1;
 if(p==Models)position[145]=float(cfg.uniform);
 if(p==Palette){
  saved=cfg.color[id];auto col=ImGui::ColorConvertU32ToFloat4(saved);
  ImGui::ColorConvertRGBtoHSV(col.x,col.y,col.z,hsv[0],hsv[1],hsv[2]);hsv[3]=col.w;
 }
}
void Screen::card(int id,float x,float y,float w){
 auto& inf=specs[id];float h=cardHeight(id);
 bool b=hot(x,y,w,h);
 float t=pulse(hover[id],b?1.f:0.f);
 bool ch=(id>=Box&&id<=Identifier)||id==Accent||id==Bug||id==Duck;
 float onA=pulse(on[id],cfg.enabled[id]?1.f:0.f);
 C base=pair(rgb(0x22222e),rgb(0xeff0f6));
 C high=pair(mix(base,accent,.085f),mix(white,accent,.105f));
 if(accent==lavender)high=mix(high,rgb(0xeeeef4),light);
 rect(x,y,w,h,fade(mix(mix(base,high,onA),pair(white,black),.03f*t),.947f),10);
 C block=mix(glyph(),accent,onA);
 rect(x+14,y+14,34,34,block,7);
 icon(x+31,y+31,inf.icon,17,mix(inf.icon==Warn?rgb(0xf6b363):dim(),rgb(0x211c30),onA));
 text(x+62,y+32,inf.label,17,ink());
 text(x+14,y+63,inf.help,14.4f,mute());
 float right=x+w-14;
 if(inf.type==1){
  float lo=id==Size?80.f:id==Speed?.5f:0.f;
  float hi=id==Size?170.f:id==Speed?2.f:100.f;
  auto& v=cfg.val[id];float l=x+14,ww=w-28;
  if(tap(x,y+72,w,45))held=id;
  if(held==id&&down){float snap=id==Speed?10.f:1.f;v=roundf(lerp(lo,hi,sat((mouse.x-l)/ww))*snap)/snap;}
  float k=pulse(position[id],sat((v-lo)/(hi-lo)),24);
  text(right-1,y+32,number(v,id==Speed?1:0).c_str(),17,ink(),1);
  rail(l,y+91,ww,k,id);
 }else if(inf.type==2){
  rect(x+14,y+80,w-28,41,pair(rgb(0x191922),white),5);
  std::string items;
  for(int j=0;j<5;j++)if(cfg.mask&(1<<j)){if(items.size())items+=", ";items+=regions[j];}
  text(x+28,y+100,items.empty()?"Select":items.c_str(),15,ink());
  chevron(right-19,y+100,1-2*pulse(on[67],popup&&open==Regions?1.f:0.f),mute());
  if(tap(x,y+75,w,55))stage(Regions,id,x+14,std::min(550.f,y+80));
 }else{
  float tx=right-35;
  toggle(tx,y+32,onA,t,true,(settings||cfg.master[tab]));
  if(ch){
   icon(tx-26,y+32,Paint,17,cfg.color[id]);
   if(tap(tx-43,y+10,33,43))stage(Palette,id,std::min(W-402.f,x+w-(id==Accent?376.f:388.f)),std::min(H-401.f,y+h+12));
  }
  if(id>=Hop&&id<=Zeus){
   float px=tx-(ch?67:26);
   if(cfg.key[id])text(px,y+32,ImGui::GetKeyName(ImGuiKey(cfg.key[id])),13,ink(),.5f);
   else icon(px,y+32,Key,16,mute());
   if(tap(px-18,y+13,36,39))stage(Binding,id,px-142,std::min(y+55,H-140.f));
  }
  if(tap(x,y,w,h)){
   if(inf.icon==Warn&&!cfg.enabled[id])stage(Warning,id);
   else cfg.enabled[id]=!cfg.enabled[id];
  }
 }
}


void Screen::panel(int idx,float x,float y,float w,float h){
 auto& io=ImGui::GetIO();bool before=can;
 bool inside=over(x-4,y,w+27,h);
 int axis=idx==1?0:idx==4?3:idx;
 // One scroll controller for both columns. The exact critically damped step
 // keeps wheel motion consistent at different render rates.
 if(idx==axis){
  bool wheelArea=idx==0||idx==3?over(x-4,y,1168-x,h):inside;
  if(can&&wheelArea&&io.MouseWheel&&!io.KeyCtrl&&held<0)
   to[axis]-=io.MouseWheel*(axis==0?100.f:axis==2?90.f:69.f);
  to[axis]=std::clamp(to[axis],0.f,limits[axis]);
  float &position=scroll[axis],&speed=scrollSpeed[axis];
  float omega=44.f,d=position-to[axis],rate=speed+omega*d,k=expf(-omega*anim);
  position=to[axis]+(d+rate*anim)*k;
  speed=(speed-omega*rate*anim)*k;
  if(fabsf(position-to[axis])<.02f&&fabsf(speed)<1.f){position=to[axis];speed=0;}
  if(position<0||position>limits[axis]){
   position=std::clamp(position,0.f,limits[axis]);speed=0;
  }
 }
 float offset=scroll[axis];
 float yy=y-offset;
 clip(x-1,y,w+2,h);
 auto section=[&](int sectionId,const char* name,int first,int last,int extra=-1){
  float total=0;bool opt=idx==5;
  float gap=opt?16:11;
  auto visible=[&](int i){return opt||matches(specs[i].label,search[tab])||matches(specs[i].help,search[tab]);};
  for(int i=first;i<=last;i++)if(visible(i))total+=cardHeight(i)+gap;
  if(extra>=0&&visible(extra))total+=cardHeight(extra)+gap;
  if(total==0)return;
  float k=1;
  if(!opt){
   can=before&&inside;
   if(tap(x,yy,w,47))cfg.collapsed[sectionId]=!cfg.collapsed[sectionId];
   k=pulse(fold[sectionId],cfg.collapsed[sectionId]?0.f:1.f,19);
   text(x+14,yy+24,name,17,pair(rgb(0xcdccd8),rgb(0x383846)));
   chevron(x+w-23,yy+24,1-2*k,mute());yy+=47;
  }
  float yy2=yy;
  clip(x,yy,w,total*k);
  float old=alpha;alpha*=smooth(k);
  for(int j=first;j<=last+(extra>=0);j++){
   int i=j<=last?j:extra;if(!visible(i))continue;
   float hh=cardHeight(i);
   can=before&&inside&&k>.92f;
   if(yy2+hh>=y&&yy2<y+h)card(i,x,yy2,w);
   yy2+=hh+gap;
  }
  alpha=old;pop();yy+=total*k+(opt?0:4+11*(1-k));
 };
 switch(idx){
  case 0:section(0,"Aimbot",Aim,Resolver);section(1,"NoRecoil",Recoil,RecoilAngle,Smoothing);break;
  case 1:section(2,"TriggerBot",Trigger,Delay);section(6,"RCS",Rcs,Rcs);break;
  case 2:section(3,"Player overlay",Box,Identifier);section(4,"Preview settings",Life,Shield);break;
  case 3:section(7,"Miscellaneous",Hop,Duck);break;
  case 4:section(5,"Important",Knife,Override);break;
  case 5:section(0,"",Accent,Light);break;
 }
 if(yy==y-offset)text(x+w/2,y+65,"No matching settings",16,mute(),.5f);
 pop();can=before;
 lengths[idx]=yy-y+offset;
 if(idx==0||idx==3)return;
 float len=std::max(lengths[idx],lengths[axis])-(idx==2?15:0),max=std::max(0.f,len-h);
 float track=x+w+13,bar=std::min(h,h*h/std::max(h,len));
 if(idx==1)bar=h*.53f;
 if(idx==1||idx==3||idx==4||idx==5)track=1157;
 if(idx==2)track=x+w+13;
 if(max>0){
  if(tap(track-4,y,16,h)){
   held=100+idx;
   float relative=mouse.y-y-sat(scroll[axis]/max)*(h-bar);
   thumbGrab=relative>=0&&relative<=bar?relative:bar*.5f;
  }
  if(held==100+idx&&down){
   to[axis]=max*sat((mouse.y-y-thumbGrab)/std::max(.01f,h-bar));
   scroll[axis]=to[axis];scrollSpeed[axis]=0;
  }
  rect(track,y,7,h,fade(glyph(),.25f),3);
  rect(track,y+sat(scroll[axis]/max)*(h-bar),7,bar,fade(glyph(),.7f),3);
 }
 limits[axis]=max;
 to[axis]=std::clamp(to[axis],0.f,max);
}
void Screen::preview(){
 text(670,153,"ESP Preview",17,ink());
 if(button(68,1115,136,34,34,Gear,nullptr,false,18))stage(Models,0,894,196);
 rect(656,177,500,566,fade(pair(rgb(0x1c1b27),plate()),.72f-.38f*light),8);
 clip(656,177,500,566);
 float x=909,y=244,w=177,h=432;
 bool dirty=drawnModel!=cfg.model||drawnStyle!=cfg.uniform;
 if(dirty){modelFade=std::max(0.f,modelFade-anim*8);if(modelFade<=0){drawnModel=cfg.model;drawnStyle=cfg.uniform;}}
 else modelFade=std::min(1.f,modelFade+anim*6);
 float oldAlpha=alpha;alpha*=smooth(modelFade);
 if(drawnModel!=2)model.draw(*this,x,y+17,drawnModel==1?.30f:angle,drawnStyle,drawnModel==1,pulse(on[69],cfg.enabled[Bones]?1.f:0.f),cfg.color[Bones]);
 alpha=oldAlpha;
 float box=pulse(on[70],cfg.enabled[Box]?1.f:0.f);
 C c=fade(cfg.color[Box],box*.82f);
 for(float s:{-1.f,1.f})for(float v:{-1.f,1.f}){
  float xx=x+s*w/2,yy=y+(v>0?h:0);
  line(xx,yy,xx-s*44,yy,c,1.35f);line(xx,yy,xx,yy-v*86,c,1.35f);
 }
 // Work in the same logical coordinates as the preview, independent of display scale.
 if(dragIndex>=0&&(!can||!cfg.enabled[Health+dragIndex]))dragIndex=-1;
 int side=-1;
 if(dragIndex>=0){
  float dx=mouse.x-x,dy=mouse.y-y-h/2;
  side=fabsf(dx)>.52f*fabsf(dy)?(dx>0?1:3):(dy>0?2:0);
  if(!down){cfg.side[dragIndex]=side;dragIndex=-1;}
 }
 for(int j=0;j<4;j++){
  float guide=chase(dropEdge[j],dragIndex>=0&&side==j?1.f:0.f,32);
  if(guide<.002f)continue;
  C hint=fade(accent,guide);
  if(j%2)line(x+(j==1?1:-1)*103,y,x+(j==1?1:-1)*103,y+h,hint,1.5f);
  else line(x-89,j==0?y-13:y+h+13,x+89,j==0?y-13:y+h+13,hint,1.5f);
 }
 const char* textLabels[]={"","","oni","42 m","Carbine","#1024"};
 int bars[4]{},labels[4]{},barIndex[4]{},labelIndex[4]{};
 for(int i=0;i<6;i++)if(i!=dragIndex&&cfg.enabled[i+Health])
  (i<2?bars:labels)[cfg.side[i]]++;
 bool taken=false;
 for(int i=0;i<6;i++){
  int id=i+Health,sd=cfg.side[i];
  bool vertical=sd%2!=0,bar=i<2,enabled=cfg.enabled[id];
  float visibility=chase(tagAlpha[i],enabled?1.f:0.f,24);
  if(!enabled&&visibility<.002f){tagHover[i]=0;continue;}
  float cx=x,cy=y+h/2;
  if(i==dragIndex){cx=mouse.x;cy=mouse.y;}
  else if(!enabled){cx=ox[i];cy=oy[i];}
  else{
   int rank=bar?barIndex[sd]++:labelIndex[sd]++;
   if(vertical){
    cx=x+(sd==1?1:-1)*(w/2+(bar?11.f*(1+rank):47.f+11*bars[sd]));
    if(!bar)cy=y+15+25*rank;
   }else{
    // At most 67 logical pixels above and below the box. Pack overflow in a row.
    float distance=bar?11.f*(1+rank):19.f+11*bars[sd]+25*rank;
    if(!bar&&19+11*bars[sd]+25*(labels[sd]-1)>54){
     cx+=96*(rank-.5f*(labels[sd]-1));
     distance=19.f+11*bars[sd];
    }
    cy=(sd==0?y:y+h)+(sd==0?-1:1)*distance;
   }
  }
  if(ox[i]==0){ox[i]=cx;oy[i]=cy;}
  float xx=chase(ox[i],cx,i==dragIndex?40:19),yy=chase(oy[i],cy,i==dragIndex?40:19);
  float bw=bar?(vertical?6:w):width(textLabels[i],16)+8,bh=bar?(vertical?h:6):19;
  bool hovered=enabled&&!modelDrag&&dragIndex<0&&hot(xx-bw/2-3,yy-bh/2-3,bw+6,bh+6);
  if(hovered&&tap(xx-bw/2-3,yy-bh/2-3,bw+6,bh+6))dragIndex=i;
  if(hovered||dragIndex==i){
   ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeAll);
   taken=true;
  }
  float glow=chase(tagHover[i],hovered||i==dragIndex?1.f:0.f,26);
  alpha=oldAlpha*visibility;
  if(i==dragIndex)rect(xx-bw/2-5,yy-bh/2-4,bw+10,bh+8,fade(black,.75f),6);
  if(bar){
   float k=sat(cfg.val[Life+i]/100);
   rect(xx-bw/2-1,yy-bh/2-1,bw+2,bh+2,black);
   rect(xx-bw/2,yy-bh/2,bw,bh,glyph());
   rect(xx-bw/2,yy-bh/2+(vertical?bh*(1-k):0),vertical?bw:bw*k,vertical?bh*k:bh,cfg.color[id]);
  }else{text(xx,yy+1,textLabels[i],16,black,.5f);text(xx,yy,textLabels[i],16,cfg.color[id],.5f);}
  if(glow>.002f)edge(xx-bw/2-3,yy-bh/2-3,bw+6,bh+6,fade(accent,.65f*glow),3);
  alpha=oldAlpha;
 }
 if(!taken&&dragIndex<0&&cfg.model==0&&hot(656,177,500,566)){
  ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeEW);
  if(tap(656,177,500,566)){modelDrag=true;grabX=mouse.x;grabAngle=pitch;}
 }
 if(!can||cfg.model!=0)modelDrag=false;
 if(modelDrag&&ImGui::IsMousePosValid()){
  ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeEW);
  pitch=grabAngle+(mouse.x-grabX)*(pi/180.f);
 }
 if(!down)modelDrag=false;
 // Preserve multi-turn motion across the +/- pi boundary. Filter fast
 // changes of direction without losing the horizontal distance travelled.
 chase(filteredYaw,pitch,32);
 chase(angle,filteredYaw,16);
 pop();
}
void Screen::script(){
 float h=614-209*chase(output,console?1.f:0.f,18);
 if(editing){
  if(!search[Scripts][0])notify("Enter a script name");
  else if(store.scripts.size()<64){
   Script a{};snprintf(a.name,sizeof a.name,"%.47s",search[Scripts]);store.scripts.push_back(a);sel=int(store.scripts.size())-1;code[0]=0;
   notify(store.save("scripts.bin",store.scripts)?"Script created":"Save failed");
  }
 }
 rect(135,129,925,h,fade(pair(rgb(0x1c1b27),plate()),.64f-.25f*light),11);edge(135,129,925,h,fade(dim(),.21f),11);
 line(201,143,201,129+h-14,fade(dim(),.24f));
 clip(135,129,925,h);
 int count=1;for(auto p=code;*p;p++)if(*p=='\n')count++;
 field("##editor",code,sizeof code,216,151,833,h-41,"",true);
 clip(136,151,64,h-41);
 for(int i=int(editorOffset/18);i<count&&i*18-editorOffset<h-41;i++)
  text(181,162+i*18-editorOffset,number(float(i+1)).c_str(),17,dim(),1);
 pop();
 pop();
 if(output>.01f){
  clip(135,139+h,925,209*output);
  rect(135,139+h,925,199,fade(plate(),.6f),11);
  text(153,168+h,"Output",16,ink());text(153,206+h,result.c_str(),16,ink());pop();
 }
 const int ico[]={Play,confirm>0?Check:Save,Terminal,Trash};
 for(int i=0;i<4;i++){
  if(button(72+i,1072,129+i*156,91,145,ico[i],nullptr,console&&i==2,31,i==3?rgb(0xff6572):accent)){
   if(i==0){
    console=true;
    std::string t(code);auto s=t.find_first_of("\"'");auto e=t.find_last_of("\"'");
    result=t.empty()?"Finished without output.":(t.starts_with("print(")&&s!=std::string::npos&&e>s)?t.substr(s+1,e-s-1):"Preview supports print(\"text\") only.";
   }
   if(i==1){
    if(sel<0&&store.scripts.size()<64){
     Script a{};snprintf(a.name,sizeof a.name,"%.47s",search[Scripts][0]?search[Scripts]:"Untitled");
     store.scripts.push_back(a);sel=int(store.scripts.size())-1;
    }
    if(sel>=0){auto& a=store.scripts[sel];snprintf(a.body,sizeof a.body,"%s",code);if(search[Scripts][0])snprintf(a.name,sizeof a.name,"%.47s",search[Scripts]);if(store.save("scripts.bin",store.scripts))confirm=1;else notify("Save failed");}
   }
   if(i==2)console=!console;
   if(i==3){
    if(sel>=0){store.scripts.erase(store.scripts.begin()+sel);if(!store.save("scripts.bin",store.scripts))notify("Save failed");}
    sel=-1;code[0]=0;search[Scripts][0]=0;result.clear();console=false;
   }
  }
 }
}
void Screen::configs(){
 if(editing){
  if(!search[Configs][0])notify("Enter a config name");
  else if(store.projects.size()<64){
   Project p{};snprintf(p.name,sizeof p.name,"%.47s",search[Configs]);p.data=cfg;store.projects.push_back(p);search[Configs][0]=0;
   notify(store.save("profiles.bin",store.projects)?"Profile saved":"Save failed");
  }
 }
 if(store.projects.empty())text(651,438,"Enter a config name above and press +",16.5f,mute(),.5f);
 if(can&&!ImGui::GetIO().KeyCtrl&&over(135,129,1029,614))to[6]-=ImGui::GetIO().MouseWheel*62;
 to[6]=std::clamp(to[6],0.f,std::max(0.f,98.f*store.projects.size()-614));
 clip(135,129,1029,614);float y=129-chase(scroll[6],to[6]);
 for(int j=0;j<int(store.projects.size());j++,y+=98){
  if(y+86<129||y>743)continue;
  auto& p=store.projects[j];rect(135,y,1029,86,plate(),10);icon(174,y+43,Folder,28,accent);text(210,y+43,p.name,17,ink());
  bool allow=can;can=can&&over(135,129,1029,614);
  if(button(80+j%8*3,913,y+21,88,44,0,"Load",false,16)){cfg=p.data;notify("Profile loaded");}
  if(button(81+j%8*3,1014,y+21,68,44,Save)){p.data=cfg;notify(store.save("profiles.bin",store.projects)?"Profile updated":"Save failed");}
  if(button(82+j%8*3,1095,y+21,48,44,Trash)){store.projects.erase(store.projects.begin()+j);notify(store.save("profiles.bin",store.projects)?"Profile deleted":"Save failed");can=allow;break;}
  can=allow;
 }
 pop();
}

void Screen::palette(){
 float x=fx,y=fy;
 auto& c=cfg.color[chosen];
 C panelBg=pair(rgb(0x1e1e2b),rgb(0xf7f8fe));
 rect(x,y,388,399,panelBg,14);edge(x,y,388,399,fade(dim(),.36f),14);
 text(x+17,y+29,specs[chosen].label,17,ink());
 if(tap(x+335,y+6,47,45))popup=false;
 icon(x+355,y+29,Close,14,mute());
 if(button(104,x+257,y+10,68,34,0,mode?"RGB":"HEX",false,14))mode=!mode;
 float xx=x+17,yy=y+57;
 auto hsvCol=[](float h,float s,float v,float a=1.f){
  float r,g,b;ImGui::ColorConvertHSVtoRGB(h,s,v,r,g,b);return ImGui::ColorConvertFloat4ToU32({r,g,b,a});};
 if(tap(xx,yy,40,222))held=151;
 if(tap(xx,yy+237,289,30))held=152;
 if(tap(xx+51,yy,302,222))held=153;
 if(held==151&&down)hsv[2]=1-sat((mouse.y-yy)/222);
 if(held==152&&down)hsv[3]=sat((mouse.x-xx)/284);
 if(held==153&&down){
  hsv[0]=sat((mouse.x-xx-69)/(16*16.8f));
  hsv[1]=1-sat((mouse.y-yy-17)/(11*17.1f));
 }
 C hue=hsvCol(hsv[0],hsv[1],1);
 rect(xx,yy,40,222,black,8);
 for(int j=0;j<111;j++){float b=j<3?float(3-j):0;rect(xx+b,yy+j*2,40-2*b,2,mix(hue,black,j/110.f));}
 float marker=yy+218*(1-hsv[2]);
 rect(xx-2,marker-1,44,7,black,3);rect(xx-1,marker,42,5,white,2);
 rect(xx+51,yy,302,222,pair(rgb(0x282837),rgb(0xd0d5df)),9);
 bool changed=held>=151&&held<=153;
 for(int i=0;i<17;i++)for(int j=0;j<12;j++){
  float u=xx+69+i*16.8f,v=yy+17+j*17.1f;
  float h=i/16.f,s=1-j/11.f;
  float r=hypotf(u-mouse.x,v-mouse.y);
  float near=chase(swatch[i][j],can?smooth(1-r/42):0,23);
  bool selected=roundf(hsv[0]*16)==i&&roundf((1-hsv[1])*11)==j;
  float radius=5.4f+near*2.9f;
  if(selected){u=xx+69+hsv[0]*16*16.8f;v=yy+17+(1-hsv[1])*11*17.1f;rect(u-10,v-10,20,20,white,4);rect(u-9,v-9,18,18,black,4);rect(u-8,v-8,16,16,hsvCol(hsv[0],hsv[1],1),4);}
  else{
   V p[4];float a=(1-near)*pi/4+pi/4;
   for(int z=0;z<4;z++)p[z]={u+radius*cosf(a+z*pi*.5f),v+radius*sinf(a+z*pi*.5f)};
   dl->AddConvexPolyFilled(p,4,al(hsvCol(h,s,1)));
  }
 }
 if(changed)c=hsvCol(hsv[0],hsv[1],hsv[2],hsv[3]);
 for(int i=0;i<32;i++)for(int j=0;j<2;j++)rect(xx+i*8.9f,yy+242+j*8.5f,9,9,(i+j)%2?dim():mute());
 dl->AddRectFilledMultiColor({xx,yy+242},{xx+285,yy+260},fade(c,0),al(c|0xff000000),al(c|0xff000000),fade(c,0));
 float x0=xx+hsv[3]*284;
 dot(x0,yy+251,11,black);dot(x0,yy+251,10,white);dot(x0,yy+251,8,c|0xff000000);
 std::string pct=number(hsv[3]*100)+"%";text(x+370,yy+251,pct.c_str(),15,mute(),1);
 rect(xx,yy+280,46,46,saved,9);clip(xx+15,yy+280,31,46);rect(xx,yy+280,46,46,c,9);pop();
 if(mode)snprintf(hex,sizeof hex,"%d, %d, %d",c&255,(c>>8)&255,(c>>16)&255);
 else if((c>>24)<255)snprintf(hex,sizeof hex,"#%02X%02X%02X%02X",c&255,(c>>8)&255,(c>>16)&255,c>>24);
 else snprintf(hex,sizeof hex,"#%02X%02X%02X",c&255,(c>>8)&255,(c>>16)&255);
 rect(xx+58,yy+280,193,46,plate(),7);text(xx+155,yy+303,hex,16,ink(),.5f);
 if(button(105,xx+263,yy+280,90,46,0,confirm>0?"Copied":"Copy",false,15)){ImGui::SetClipboardText(hex);confirm=1;}
}
void Screen::modals(){
 float a=veil;
 if(a<.003f){open=None;return;}
 can=popup;alpha=a;float x=fx,y=fy;
 float w=388,h=399;
 if(open==Warning){
  if(effect.draw)effect.draw(effect.user,dl,time,light,framebuffer,accent,smooth(a));
  else rect(0,0,W,H,fade(black,.37f),13);
  x=335;y=252+(1-a)*10;w=508;h=268;
  shadow(x,y,w,h,11);rect(x,y,w,h,fade(pair(rgb(0x21212e),rgb(0xf4f5fb)),.965f),11);
  icon(x+254,y+51,Warn,39,rgb(0xffaf55));
  text(x+254,y+101,specs[chosen].label,19,ink(),.5f);
  text(x+254,y+140,"Are you sure you want to enable this feature?",16,mute(),.5f);
  line(x,y+199,x+w,y+199,glyph());line(x+254,y+199,x+254,y+h,glyph());
  for(int j=0;j<2;j++){
   float xx=x+254*j,b=pulse(hover[106+j],hot(xx,y+200,254,68)?1.f:0.f);
   rect(xx,y+200,254,68,fade(j?accent:rgb(0xff8375),.15f*b),6);
   text(xx+127,y+234,j?"Enable":"Cancel",17,j?ink():rgb(0xff8a82),.5f);
   if(tap(xx,y+200,254,68)){cfg.enabled[chosen]=j!=0;popup=false;}
  }
 }else{
  if(open==Models){w=254;h=280;}
  if(open==Sections){w=197;x=905;h=tab==Scripts?std::min(380.f,53.f+store.scripts.size()*40):220;}
  if(open==Regions){w=467;h=215;}
  if(open==Binding){w=265;h=115;}
  if(!(chosen==Accent&&open==Palette))rect(0,0,W,H,fade(pair(rgb(0x11111a),white),.53f),13);
  if(open!=Palette)y-=5*(1-smooth(a));
  shadow(x,y,w,h,10);
  if(open==Palette)palette();
  else{
   rect(x,y,w,h,pair(rgb(0x20202c),rgb(0xf7f7fc)),10);
   if(open==Models){
    text(x+26,y+25,"FBI Agent",16,mute());
    const char* names[]={"3D model","Static model","No model"};
    for(int i=0;i<3;i++){
     float py=y+46+i*43;
     float hv=chase(hover[141+i],hot(x+10,py,234,43)?1.f:0.f,22);
     rect(x+10,py,234,43,fade(glyph(),i==cfg.model?.61f:hv*.42f),4);
     if(i==cfg.model)rect(x+11,py+14,2,15,accent);
     text(x+25,py+21,names[i],16,i==cfg.model?ink():mute());
     if(tap(x+10,py,234,43)){cfg.model=i;popup=false;}
    }
    float selector=chase(position[145],float(cfg.uniform),24);
    for(int j=0;j<2;j++){
     float px=x+12+j*121;
     float hv=chase(hover[145+j],hot(px,y+187,110,34)?1.f:0.f,22);
     rect(px,y+187,110,34,mix(pair(rgb(0x191922),white),accent,hv*.13f),7);
     if(tap(px,y+187,110,34))cfg.uniform=j;
    }
    rect(x+12+121*selector,y+187,110,34,accent,7);
    for(int j=0;j<2;j++)
     text(x+67+j*121,y+204,j?"Graphite":"FBI Navy",15,mix(mute(),rgb(0x181725),j?selector:1-selector),.5f);
    if(button(108,x+12,y+232,231,36,0,"Reset layout",false,15)){Settings q;std::copy(q.side,q.side+6,cfg.side);pitch=0;}
   }else if(open==Regions){
    for(int i=0;i<5;i++){
     float py=y+43*i;bool hit=hot(x,py,w,43),sel=cfg.mask&(1<<i);
     rect(x,py,w,43,fade(glyph(),.38f*float(sel)+.50f*pulse(hover[111+i],hit?1.f:0.f)),5);
     if(sel)rect(x+3,py+14,3,14,accent);
     text(x+15,py+22,regions[i],15,sel?ink():mute());
     if(tap(x,py,w,43))cfg.mask^=1<<i;
    }
   }else if(open==Sections){
    clip(x,y,w,h);
    int count=tab==Scripts?int(store.scripts.size())+1:5;
    float start=y+6;
    if(tab==Scripts){
     if(hot(x,y,w,h))scriptScroll-=ImGui::GetIO().MouseWheel*44;
     scriptScroll=std::clamp(scriptScroll,0.f,std::max(0.f,count*41+12-h));
     start-=scriptScroll;
    }
    for(int i=0;i<count;i++){
     float py=start+i*41;
     const char* label=tab!=Scripts?titles[i]:i?store.scripts[i-1].name:"Executor";
     float hv=chase(hover[160+i],hot(x,py,w,41)?1.f:0.f,22);
     if(hv>.002f)rect(x+4,py,w-8,41,fade(glyph(),hv),6);
     text(x+15,py+20,label,16,ink());
     if(over(x,y,w,h)&&tap(x,py,w,41)){
      if(tab!=Scripts)select(i);
      else if(i){sel=i-1;auto& sc=store.scripts[sel];snprintf(code,sizeof code,"%s",sc.body);snprintf(search[Scripts],96,"%s",sc.name);}
      popup=false;
     }
    }pop();
   }else if(open==Binding){
    int& binding=chosen>=OptionCount?cfg.pageKey[chosen-OptionCount]:cfg.key[chosen];
    text(x+15,y+25,chosen>=OptionCount?titles[chosen-OptionCount]:specs[chosen].label,17,ink());
    text(x+15,y+55,"Press a key to assign",15,mute());
    if(button(118,x+14,y+74,w-28,32,0,"Clear",false,15)){binding=0;popup=false;}
    if(popup)for(int k=ImGuiKey_NamedKey_BEGIN;k<ImGuiKey_MouseLeft;k++)if(k!=ImGuiKey_Escape&&ImGui::IsKeyPressed(ImGuiKey(k),false)){
     binding=k;popup=false;break;
    }
   }
  }
 }
 if(click&&!over(x,y,w,h)){popup=false;click=false;}
 alpha=1;
}
void Screen::draw(){
 auto& io=ImGui::GetIO();
 mouse=io.MousePos;down=io.MouseDown[0];click=ImGui::IsMouseClicked(0);drag=false;
 if(!down)held=-1;
 dt=std::min(io.DeltaTime,.09f);anim=dt*std::clamp(cfg.val[Speed],.5f,2.f);time+=dt;
 notice-=dt;confirm-=dt;
 // The two theme transitions have distinct envelopes. Interpolate the measured
 // relative luminance samples in seconds and resume at the current shade on reversal.
 if(themeTarget!=cfg.enabled[Light]){
  themeTarget=cfg.enabled[Light];themeFrom=light;themeProgress=0;
 }
 if(themeTarget){
  constexpr float ramp[]={0,.08f,.235f,.485f,.72f,.78f,.86f,.92f,.95f,.97f,.985f,.993f,1};
  themeProgress=std::min(themeProgress+anim*60.f,12.f);
  int j=std::min(11,int(themeProgress));
  light=lerp(themeFrom,1,lerp(ramp[j],ramp[j+1],themeProgress-j));
 }else chase(light,0,20.2f);
 
 accent=cfg.enabled[Accent]?mix(lavender,cfg.color[Accent]|0xff000000,(cfg.color[Accent]>>24)/255.f):lavender;
 if(held!=Size)zoom=std::clamp(cfg.val[Size]*.01f,.8f,1.7f);
 if(ImGui::IsKeyPressed(ImGuiKey_Escape,false)){
  if(popup)popup=false;else if(settings)settings=false;else if(!io.WantTextInput)close=true;
 }
 if(!io.WantTextInput&&open==None&&ImGui::IsKeyPressed(ImGuiKey_Insert,false))mini=true;
 if(!io.WantTextInput&&!settings&&open==None)for(int i=0;i<OptionCount;i++)if(cfg.key[i]&&ImGui::IsKeyPressed(ImGuiKey(cfg.key[i]),false))cfg.enabled[i]=!cfg.enabled[i];
 if(!io.WantTextInput&&!settings&&open==None)for(int i=0;i<5;i++)
  if(cfg.pageKey[i]&&ImGui::IsKeyPressed(ImGuiKey(cfg.pageKey[i]),false))cfg.master[i]=!cfg.master[i];
 can=!settings&&!popup;
 if(can&&!io.WantTextInput)for(int i=0;i<5;i++)if(ImGui::IsKeyPressed(ImGuiKey(ImGuiKey_F1+i),false))select(i);
 alpha=1;
 ImGui::SetNextWindowPos({0,0});ImGui::SetNextWindowSize({float(W),float(H)});
 ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,{0,0});ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize,0);
 ImGui::Begin("##senses",nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoBackground|ImGuiWindowFlags_NoScrollWithMouse);
 dl=ImGui::GetWindowDrawList();
 if(effect.draw)effect.draw(effect.user,dl,time,light,framebuffer,accent,-1);else rect(0,0,W,H,pair(rgb(0x1c1b2a),white),13);
 nav();
 if(wanted!=tab){
  page=std::max(0.f,page-anim*9.7f);
  if(page<=0){tab=wanted;held=-1;dragIndex=-1;}
 }else page=std::min(1.f,page+anim*6.6f);
 header();
 bool enabled=can;can=enabled&&page>.65f;
 alpha=smooth(page);
 if(tab==General){panel(0,135,130,495,627);panel(1,645,130,495,627);}
 if(tab==Movement){panel(3,135,130,495,627);panel(4,645,130,495,627);}
 if(tab==Visuals){panel(2,135,130,474,613);preview();}
 if(tab==Scripts)script();
 if(tab==Configs)configs();
 editing=false;
 alpha=1;
 chase(drawer,settings?1.f:0.f,19);
 if(drawer>.001f){
  alpha=drawer;can=settings&&!popup;
  rect(0,0,W,H,fade(pair(rgb(0x1a1924),white),.5f),13);
  float x=657+239*(1-drawer);
  if(can&&click&&mouse.x<x){settings=false;click=false;}
  shadow(x,14,506,744,10,.16f);
  rect(x,14,506,744,pair(rgb(0x1a1b26),rgb(0xf9faff)),10);
  rect(x,14,506,48,plate(),6);icon(x+24,38,Gear,18,mute());text(x+48,38,"UI Settings",18,ink(),0,3);
  if(tap(x,14,506,48))settings=false;
  panel(5,x+14,78,466,664);alpha=1;
 }
 chase(veil,popup?1.f:0.f,open==Warning?(popup?11.f:20.f):(popup?23.f:30.f));
 modals();
 if(notice>0){alpha=sat(notice*5);rect(416,694,346,45,plate(),9);text(589,716,toast.c_str(),16,ink(),.5f);alpha=1;}
 fresh=false;
 ImGui::End();ImGui::PopStyleVar(2);
}
}


