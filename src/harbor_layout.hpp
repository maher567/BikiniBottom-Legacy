#pragma once
#include <algorithm>
#include <cmath>
#include "collision.hpp"
namespace bb {
struct HarborLayout {
 static bool officeBlocked(float x,float z){constexpr float r=.35f;constexpr float b[][4]={{8.5f,8.8f,5.8f,9.8f},{13.2f,13.5f,5.8f,9.8f},{8.5f,13.5f,5.8f,6.1f},{8.5f,10.1f,9.5f,9.8f},{11.9f,13.5f,9.5f,9.8f},{9,13,6.3f,7.2f}};for(auto& a:b)if(diskBox(x,z,r,a[0],a[1],a[2],a[3]))return true;return std::hypot(x-39,z-12)<1.8f;}
 static bool navigable(float x,float z,float y=2.5f){
  if(x<13||x>40||z<18||z>42||y<2.2f||y>8)return false;
  const float low=y-1.25f,high=y+2.f;
  if(overlapHeight(low,high,0,2.2f)&&diskBox(x,z,2.7f,24.35f,27.65f,13.4f,33.35f))return false;
  if(overlapHeight(low,high,.5f,4.2f)&&(disks(x,z,2.7f,35,27,2.5f)||disks(x,z,2.7f,16,37,2.5f)))return false;
  for(float a:{11.f,39.f})for(float b:{19.f,39.f})if(overlapHeight(low,high,.15f,2.1f)&&disks(x,z,2.7f,a,b,.55f))return false;
  return true;
 }
};
struct Submersible {
 float x=17,y=2.5f,z=23,yaw=3.14159265f,speed=0,propeller=0;
 void drive(float dt,float throttle,float steering,float vertical){dt=std::clamp(dt,0.f,.05f);throttle=std::clamp(throttle,-1.f,1.f);steering=std::clamp(steering,-1.f,1.f);vertical=std::clamp(vertical,-1.f,1.f);yaw=std::remainder(yaw+steering*1.4f*dt,6.2831853f);float target=throttle*5;speed+=std::clamp(target-speed,-4*dt,4*dt);float nx=x+std::sin(yaw)*speed*dt,nz=z-std::cos(yaw)*speed*dt;float ny=std::clamp(y+vertical*2*dt,2.2f,8.f);if(HarborLayout::navigable(x,z,ny))y=ny;if(HarborLayout::navigable(nx,nz,y)){x=nx;z=nz;}else speed=0;propeller=std::remainder(propeller+(90+75*std::abs(speed))*dt,360.f);}
};
}
