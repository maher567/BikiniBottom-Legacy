#pragma once
#include <algorithm>
#include <cmath>
namespace bb {
struct HarborLayout {
 static bool officeBlocked(float x,float z){constexpr float r=.35f;constexpr float b[][4]={{8.5f,8.8f,5.8f,9.8f},{13.2f,13.5f,5.8f,9.8f},{8.5f,13.5f,5.8f,6.1f},{8.5f,10.1f,9.5f,9.8f},{11.9f,13.5f,9.5f,9.8f},{9,13,6.3f,7.2f}};for(auto& a:b)if(x+r>a[0]&&x-r<a[1]&&z+r>a[2]&&z-r<a[3])return true;return std::hypot(x-39,z-12)<1.8f;}
 static bool navigable(float x,float z){return x>=13&&x<=40&&z>=18&&z<=42&&!(std::abs(x-26)<3.8f&&z<35.5f)&&std::hypot(x-35,z-27)>5.2f&&std::hypot(x-16,z-37)>5.2f;}
};
struct Submersible {
 float x=17,y=2.5f,z=23,yaw=3.14159265f,speed=0,propeller=0;
 void drive(float dt,float throttle,float steering,float vertical){dt=std::clamp(dt,0.f,.05f);throttle=std::clamp(throttle,-1.f,1.f);steering=std::clamp(steering,-1.f,1.f);vertical=std::clamp(vertical,-1.f,1.f);yaw=std::remainder(yaw+steering*1.4f*dt,6.2831853f);float target=throttle*5;speed+=std::clamp(target-speed,-4*dt,4*dt);float nx=x+std::sin(yaw)*speed*dt,nz=z-std::cos(yaw)*speed*dt;if(HarborLayout::navigable(nx,nz)){x=nx;z=nz;}else speed=0;y=std::clamp(y+vertical*2*dt,2.2f,8.f);propeller=std::remainder(propeller+(90+75*std::abs(speed))*dt,360.f);}
};
}
