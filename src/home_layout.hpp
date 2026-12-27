#pragma once
#include <cmath>
#include "collision.hpp"
namespace bb {
struct HomeLayout {
 static constexpr float x=-31, z=-28, radius=4.7f, doorZ=4.5f;
 static bool doorway(float lx,float lz){return std::abs(lx)<1.05f && lz>3.8f && lz<5.1f;}
 static bool nearDoor(float wx,float wz){return std::hypot(wx-x,wz-z-doorZ)<2.4f;}
 static bool inside(float wx,float wz){return std::hypot(wx-x,wz-z)<4.3f;}
 static bool blocked(float wx,float wz,bool open){
  float lx=wx-x,lz=wz-z,r=std::hypot(lx,lz);
  if(r>=4.35f&&r<=5.05f&&!(open&&doorway(lx,lz)))return true;
  // The floor plan uses the same footprints as the visible furniture.
  constexpr float furniture[][4]={{-3.35f,-1.7f,.05f,2.25f},{1.55f,3.25f,-2.7f,-.15f},{-3.15f,-.75f,-2.8f,-1.65f},{1.7f,3.2f,1.05f,2.15f},{-.65f,.65f,-1.05f,.25f}};
  for(auto &f:furniture)if(diskBox(lx,lz,.35f,f[0],f[1],f[2],f[3]))return true;
  return false;
 }
};
}
