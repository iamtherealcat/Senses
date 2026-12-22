#pragma once
#include "imgui.h"
namespace studio {
constexpr int W=1178,H=772;
enum Page{General,Visuals,Movement,Scripts,Configs};
enum Option{Aim,Silent,Fov,Resolver,Recoil,RecoilAngle,Trigger,Hitboxes,ZoomOnly,Hit,Delay,
 Box,Bones,Health,Armor,Player,Distance,Weapon,Identifier,Life,Shield,
 Hop,Edge,Ladder,Jump,Bug,Duck,Knife,Zeus,Override,
 Accent,Size,Speed,Watermark,Spectators,Light,Smoothing,Rcs,OptionCount};
enum Popup{None,Warning,Palette,Models,Regions,Sections,Binding};
namespace pose {struct Rig;}
struct Effect {
 void* mesh{};
 const pose::Rig* rig{};
 ImTextureID(*project)(void*,float yaw,int style,float lift){};
 void* user{}; void(*draw)(void*,ImDrawList*,float,float,float,ImU32,float){}; };
}
