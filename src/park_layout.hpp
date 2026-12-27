#pragma once
#include <cmath>
#include "collision.hpp"
namespace bb {
struct ParkLayout {
 static constexpr float x=38,z=-19,front=-16.5f;
 static bool nearDoor(float wx,float wz){return std::hypot(wx-x,wz-front)<2.5f;}
 static bool inDoor(float wx,float wz){return std::abs(wx-x)<1.15f&&std::abs(wz-front)<.65f;}
 static bool inside(float wx,float wz){return std::abs(wx-x)<2.25f&&std::abs(wz-z)<2.25f;}
 static bool blocked(float wx,float wz,bool open){
  constexpr float r=.35f;
  constexpr float boxes[][4]={{35.5f,35.75f,-21.5f,-16.5f},{40.25f,40.5f,-21.5f,-16.5f},{35.5f,40.5f,-21.5f,-21.25f},{35.5f,37.1f,-16.75f,-16.5f},{38.9f,40.5f,-16.75f,-16.5f},{36,39.8f,-21,-20},{18,32,-28,-24},{32,38,-36,-31}};
  for(auto& b:boxes)if(diskBox(wx,wz,r,b[0],b[1],b[2],b[3]))return true;
  if(!open&&inDoor(wx,wz))return true;
  return std::hypot(wx-12,wz+19)<3.35f;
 }
};
}
