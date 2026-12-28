#pragma once
#include <algorithm>
#include <cmath>
#include "collision.hpp"
#include "city_navigation.hpp"
namespace bb {
struct HarborLayout {
 static bool officeBlocked(float x,float z){constexpr float r=.35f;constexpr float b[][4]={{8.5f,8.8f,5.8f,9.8f},{13.2f,13.5f,5.8f,9.8f},{8.5f,13.5f,5.8f,6.1f},{8.5f,10.1f,9.5f,9.8f},{11.9f,13.5f,9.5f,9.8f},{9,13,6.3f,7.2f}};for(auto& a:b)if(diskBox(x,z,r,a[0],a[1],a[2],a[3]))return true;return std::hypot(x-39,z-12)<1.8f;}
 // [SUB_LIMITS] سقف الارتفاع ونطاق الميناء المنخفض.
 static constexpr float maxAltitude=24.f;
 static bool harbor(float x,float z){return x>=13&&x<=40&&z>=18&&z<=42;}
 // [SUB_COLLISION] حدود العالم وتداخل حجم الغواصة مع ارتفاع العوائق.
 static bool navigable(float x,float z,float y=2.5f){
  if(!std::isfinite(x)||!std::isfinite(z)||!std::isfinite(y)||x< -63||x>63||z< -63||z>63||y<2.2f||y>maxAltitude)return false;
  if(!harbor(x,z)&&y<6.f)return false;
  if(!cityFlightClear(x,z,y))return false;
  const float low=y-1.25f,high=y+2.f;
  if(overlapHeight(low,high,0,2.2f)&&diskBox(x,z,2.7f,24.35f,27.65f,13.4f,33.35f))return false;
  if(overlapHeight(low,high,.5f,4.2f)&&(disks(x,z,2.7f,35,27,2.5f)||disks(x,z,2.7f,16,37,2.5f)))return false;
  for(float a:{11.f,39.f})for(float b:{19.f,39.f})if(overlapHeight(low,high,.15f,2.1f)&&disks(x,z,2.7f,a,b,.55f))return false;
  return true;
 }
};
// [SUB_DRIVE] موضع البداية، الاتجاه، السرعة وحركة المروحة.
struct Submersible {
 float x=17,y=2.5f,z=23,yaw=3.14159265f,speed=0,propeller=0;
 // [SUB_SPEED] السرعة القصوى 5، التسارع 4، الدوران 1.4 راديان/ث، الصعود 2 وحدة/ث.
 // يتحقق من صلاحية الارتفاع أولا ثم الموضع الأفقي قبل اعتماد الحركة.
 void drive(float dt,float throttle,float steering,float vertical){dt=std::clamp(dt,0.f,.05f);throttle=std::clamp(throttle,-1.f,1.f);steering=std::clamp(steering,-1.f,1.f);vertical=std::clamp(vertical,-1.f,1.f);yaw=std::remainder(yaw+steering*1.4f*dt,6.2831853f);float target=throttle*5;speed+=std::clamp(target-speed,-4*dt,4*dt);float nx=x+std::sin(yaw)*speed*dt,nz=z-std::cos(yaw)*speed*dt;float ny=std::clamp(y+vertical*2*dt,2.2f,HarborLayout::maxAltitude);if(HarborLayout::navigable(x,z,ny))y=ny;if(HarborLayout::navigable(nx,nz,y)){x=nx;z=nz;}else speed=0;propeller=std::remainder(propeller+(90+75*std::abs(speed))*dt,360.f);}
};
}
