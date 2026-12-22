#pragma once
#include "../src/ui/screen.hpp"
namespace tests {
using namespace studio;
constexpr int start=470,last=7610;
struct Event {int frame,x,y,action=0;float wheel=1.f;};
enum { Press=1,Drag=2,Drop=3,WheelDown=4,WheelUp=5,PageKey=10 };
// The clock is the source video's decoded frame index, including its opening.
constexpr Event route[]={
 {470,598,60},{580,575,60},{653,580,164},
 {669,598,209,Press},{736,713,490,Press},{776,596,305,Press},{802,462,485,Press},
 {832,596,305,Press},{859,713,490,Press},
 {889,389,463,Drag},{906,508,469},{936,615,466},{980,471,468},{1030,285,468},{1090,158,467},{1115,225,467},{1162,478,469},{1206,614,469},{1235,492,468},{1265,364,468,Drop},
 {1310,600,532,Press},{1331,433,540,WheelDown},{1359,458,538,WheelUp},{1395,531,57,Press},{1432,407,414,WheelDown},
 {1490,601,526,Press},{1512,601,526,Press},{1530,601,557,WheelUp},{1571,601,147,Press},{1606,601,147,Press},{1649,1090,210,Press},{1690,750,490,Press},
 {1721,933,376,Press},{1748,743,459,Press},{1762,737,500,Press},{1779,721,547,Press},
 {1802,753,372,Press},{1834,753,413,Press},{1851,626,424,Press},
 {1903,1112,462,Press},{1920,892,608,Drag},{1977,1098,608,Drop},{2005,898,737,Drag},{2030,1098,737,Drop},
 {2092,65,290,WheelDown},{2161,65,290,WheelDown},{2197,65,290,WheelDown},{2218,65,290,WheelUp},
 {2243,65,290,WheelUp},{2309,65,290,WheelUp},{2346,65,290,WheelDown},
 // The original has three separate drags. A short gap between them
 // repositions the pointer without rotating the model.
 {2379,860,348},{2384,910,353},{2394,879,360,Drag},{2414,1119,370,Drop},
 {2424,974,364},{2434,879,368,Drag},{2523,1027,370,Drop},{2527,840,348},
 {2555,587,306,Press},{2574,833,388},{2579,887,398,Drag},{2623,1241,395,Drop},
 {2670,1132,154,Press},{2714,1030,306,Press},{2760,1132,154,Press},{2792,1030,264,Press},
 {2821,1132,154,Press},{2860,1083,398,Press},{2893,700,400,Press},
 {2924,546,306,Press},{2980,573,446,Press},{3042,475,677},{3060,435,571},{3100,324,466},
 {3140,256,444,Drag},{3190,256,620},{3240,256,445,Drop},{3300,561,446,Press},
 {3380,523,401},{3440,497,680,Drag},{3481,232,680},{3540,574,680,Drop},{3668,694,491,Press},
 {3691,490,318,WheelDown},{3695,490,318,WheelDown},{3698,490,318,WheelDown},
 {3716,490,318,WheelDown},{3719,490,318,WheelDown},{3722,490,318,WheelDown},{3751,590,382,Press},
 {3801,67,365,WheelDown},{3804,67,365,WheelDown},{3827,67,365,WheelUp},{3832,67,365,WheelDown},
 {3870,67,365,PageKey+Visuals},{3882,67,365,PageKey+Scripts},
 {3913,67,365,WheelUp},{3927,67,365,WheelUp},{3930,67,365,WheelUp},
 {3956,67,365,WheelUp},{3959,67,365,WheelUp},{3973,67,365,WheelUp},
 {4010,67,290,WheelDown},{4035,67,290,WheelDown},{4062,67,290,PageKey+Movement},{4098,67,290,WheelDown},
 {4200,1116,193,Press},{4280,1116,360,Press},{4337,1116,510,Press},{4376,1116,675,Press},
 {4508,64,290,WheelUp},{4534,64,290,WheelUp},{4578,64,290,WheelUp},{4608,64,290,WheelUp},
 {4642,64,290,WheelUp},{4676,64,290,WheelUp},{4707,64,290,WheelUp},
 {4753,387,286,WheelUp},{4756,387,286,WheelUp},{4760,387,286,WheelUp,1.25f},
 {4780,387,286,WheelUp},{4781,387,286,WheelUp},{4786,387,286,WheelUp},{4831,531,57,Press},{4860,588,209,Press},{4884,588,306,Press},
 {4908,588,403,Press},{4932,588,500,Press},{4956,588,597,Press},{4980,588,694,Press},
 {5060,1132,154,Press},{5095,1030,306,Press},{5136,773,259,Drag},{5163,1042,318,Drop},
 {5194,1042,284,Drag},{5209,922,340},{5225,775,321,Drop},{5311,1132,154,Press},{5343,1014,349,Press},
 {5413,1132,154,Press},{5441,1014,264,Press},
 {5500,63,291,WheelUp},{5558,63,291,WheelUp},{5589,63,291,WheelUp},{5626,63,291,WheelUp},
 {5663,63,291,WheelUp},{5694,63,291,WheelUp},
 {5790,1139,57,Press},{5849,782,271,Drag},{5868,875,271,Drop},{5906,862,271,Drag},{5912,802,271,Drop},
 {5974,1113,478,Press},{6006,1113,580,Press},{6042,1113,682,Press},{6099,561,458,Press},
 {6163,596,305,Press},{6182,596,305,Press},{6240,716,493,Press},{6275,1139,57,Press},
 {6432,833,404,Drag},{6490,977,404,Drop},
 {6555,1075,110,Press},{6590,1051,287,Drag},{6620,1063,301},{6645,988,265},{6669,1088,285},{6692,1102,279},{6765,1102,279},{6793,1014,282},
 {6825,1014,282},{6845,992,296},{6870,964,275},{6895,930,264},{6920,886,265},{6945,886,278},{6970,1083,283},{6995,1102,267,Drop},{7028,693,559,Press},
 {7096,1113,682,Press},{7139,472,340,Press},{7190,326,60,Drag},{7275,328,61,Drop},
 {7310,1139,57,Press},{7344,1075,110,Press},{7388,1104,266,Press},{7410,1045,484,Drag},{7441,894,484,Drop},{7461,690,461,Press},
 {7500,511,119},{7515,512,110,Press},{7610,530,380}
};
// Local mouse positions, in logical pixels at 60 Hz. No model rotations
// are injected. The last part of the third drag continues beyond the crop.
inline V pointerAt(int frame,V fallback){
 static constexpr V spinSamples[]={
  {879,360},{879,360},{881,361},{890,363},{901,364},{914,364},{931,364},{951,365},
  {976,365},{997,367},{1019,367},{1037,368},{1054,370},{1069,370},{1079,370},{1089,370},
  {1097,370},{1106,370},{1113,370},{1119,370},{1119,370},
  {879,368},{880,370},{886,370},{894,371},{906,371},{917,371},{930,371},{944,371},
  {957,371},{973,370},{989,370},{1003,370},{1020,370},{1033,370},{1041,370},{1050,370},
  {1059,368},{1066,368},{1073,368},{1079,367},{1081,367},{1084,367},{1084,367},{1084,367},
  {1084,367},{1084,367},{1084,367},{1079,367},{1067,367},{1050,368},{1024,370},{997,373},
  {967,375},{930,378},{890,378},{854,378},{817,378},{786,378},{757,378},{736,377},
  {723,377},{719,377},{719,377},{721,375},{734,375},{764,375},{804,375},{853,375},
  {900,375},{947,375},{987,377},{1017,377},{1036,377},{1046,377},{1047,377},{1047,377},
  {1046,377},{1036,377},{1020,377},{996,377},{966,377},{924,377},{883,378},{847,380},
  {813,381},{784,381},{761,381},{747,381},{739,381},{739,381},{739,381},{743,381},
  {754,381},{776,381},{806,381},{839,381},{881,380},{929,378},{977,377},{1017,375},
  {1053,375},{1077,375},{1087,375},{1089,375},{1089,375},{1087,375},{1080,375},{1070,375},
  {1054,373},{1027,370},
  {887,398},{897,398},{906,398},{917,400},{929,400},{943,401},{956,401},{964,402},
  {974,404},{983,404},{993,404},{1001,405},{1011,405},{1019,405},{1024,405},{1029,405},
  {1033,405},{1039,405},{1044,405},{1051,405},{1059,405},{1064,405},{1073,405},{1080,405},
  {1089,405},{1096,405},{1106,404},{1114,402},{1123,401},{1133,398},{1141,397},{1149,395},
  {1156,395},
 };
 if(frame>=2394&&frame<=2414)return spinSamples[0+frame-2394];
 if(frame>=2434&&frame<=2523)return spinSamples[21+frame-2434];
 if(frame>=2579&&frame<=2611)return spinSamples[111+frame-2579];
 if(frame>=2612&&frame<=2623)return {std::min(1241.f,1156.f+(frame-2611)*8.55f),395};
 return fallback;
}
struct Route {
 size_t j=0;bool down=false;int release=0,key=0;
 void step(ImGuiIO& io,int f){
  if(key){io.AddKeyEvent(ImGuiKey(key),false);key=0;}
  if(release==f)down=false;
  if(j+1<std::size(route)&&route[j+1].frame<=f)++j;
  const auto& a=route[j];auto& b=route[std::min(j+1,std::size(route)-1)];
  float t=smooth(1-float(b.frame-f)/std::clamp(b.frame-a.frame-(a.action==Press?4:0),1,down?150:46));
  // Release at the endpoint before travelling to the next control.
  if(a.action==Drop&&f==a.frame+1)t=0;
  V point=pointerAt(f,{lerp(float(a.x),float(b.x),t),lerp(float(a.y),float(b.y),t)});
  io.AddMousePosEvent(point.x,point.y);
  if(f==a.frame){
   int act=a.action;
   if(act==Drag||act==Press){down=true;release=act==Press?f+3:0;}
   if(act==Drop)release=f+1;
   if(act==WheelDown||act==WheelUp)io.AddMouseWheelEvent(0,act==WheelDown?-a.wheel:a.wheel);
   if(act>=PageKey){key=ImGuiKey_F1+act-PageKey;io.AddKeyEvent(ImGuiKey(key),true);}
  }
  io.AddMouseButtonEvent(0,down);
 }
};
inline bool snapshot(int f){
 constexpr int samples[]={540,699,780,1320,1440,1500,1590,1740,1810,2040,2160,2190,2220,2415,2460,2476,2506,2565,2602,2610,2645,2700,2740,2880,3060,3430,3790,3900,3954,4050,4070,4260,4440,4740,5020,5220,5380,5580,5820,6040,6228,6410,6970,7180,7560};
 for(int s:samples)if(s==f)return true;return false;
}
inline bool check(const Screen& m,int f){
 const auto& c=m.cfg;
 if(m.dl->VtxBuffer.Size<100||m.close)return false;
 switch(f){
  case 700:return m.open==Warning&&m.popup;
  case 810:return c.enabled[Aim]&&!c.enabled[Silent];
  case 1320:return c.enabled[Silent]&&c.enabled[Resolver]&&c.val[Fov]==46;
  case 1440:return m.scroll[0]>80&&c.master[0];
  case 1500:return c.collapsed[1];
  case 1590:return !c.collapsed[1]&&c.collapsed[0];
  case 1740:return m.open==Regions&&c.enabled[Trigger];
  case 2040:return c.mask==31&&c.enabled[ZoomOnly]&&c.val[Hit]==94&&c.val[Delay]==94;
  case 2160:return m.tab==Visuals;
  case 2190:return m.tab==Movement;
  case 2415:return cosf(m.angle)<-.65f;
  case 2460:return sinf(m.angle)>.85f;
  case 2476:return cosf(m.angle)<-.76f;
  case 2506:return cosf(m.angle)<-.65f;
  case 2602:return cosf(m.angle)<-.92f&&c.enabled[Bones];
  case 2645:return cosf(m.angle)>.85f&&!m.modelDrag;
  case 2610:return c.enabled[Bones];
  case 2740:return c.model==1;
  case 2880:return c.model==0&&c.uniform;
  case 3060:return m.open==Palette&&m.chosen==Bones;
  case 3713:return fabsf(m.scroll[2]-270)<1;
  case 3790:return c.enabled[Identifier]&&m.scroll[2]>500;
  case 3900:return m.tab==Scripts;
  case 3954:return m.tab==General&&m.page>.99f;
  case 4050:return m.tab==Configs;
  case 4260:return m.console;
  case 4440:return !m.console;
  case 4775:return fabsf(m.scroll[2]-213.5f)<1;
  case 4810:return m.scroll[2]<.1f;
  case 5020:return !c.enabled[Bones]&&!c.enabled[Box]&&!c.enabled[Distance];
  case 5300:return c.side[4]==1&&c.side[5]==3;
  case 5380:return c.model==2;
  case 5557:return m.tab==General&&m.page>.99f;
  case 5820:return m.settings&&m.drawer>.95f;
  case 5890:return c.val[Size]==119;
  case 6228:return m.light>.96f&&c.val[Size]==104&&m.open==Warning;
  case 6970:return m.open==Palette&&m.chosen==Accent&&c.val[Speed]==1.5f;
  case 7180:return m.light<.01f;
  case 7560:return !m.settings&&m.tab==General&&m.actions>=100;
 }
 return true;
}
}
