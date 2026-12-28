#pragma once
#include <cmath>
#include <algorithm>
namespace bb {
// [LEAF] أقرب نقطة على ورقة الباب الدوارة لاختبار اصطدام اللاعب.
inline bool nearLeaf(float x,float z,float hx,float hz,float length,float angle){
 const float a=angle*3.14159265358979323846f/180.f, dx=std::cos(a), dz=std::sin(a);
 const float t=std::clamp((x-hx)*dx+(z-hz)*dz,0.f,length);
 return std::hypot(x-hx-t*dx,z-hz-t*dz)<.48f;
}
inline bool sweptLeaf(float x,float z,float hx,float hz,float length,float from,float to){
 const int steps=std::max(1,int(std::ceil(std::abs(to-from)/2.f)));
 for(int i=0;i<=steps;i++)if(nearLeaf(x,z,hx,hz,length,from+(to-from)*i/steps))return true;
 return false;
}
// [SAFE_DOOR] فحص المسار بين الزاويتين قبل اعتماد حركة الباب.
inline float safeLeafStep(float value,bool& target,float dt,float x,float z,float hx,float hz,float length,float degrees){
 const float next=std::clamp(value+(target?1.f:-1.f)*dt*2,0.f,1.f);
 if(next!=value&&sweptLeaf(x,z,hx,hz,length,value*degrees,next*degrees)){target=value>=.5f;return value;}
 return next;
}
// [ORBIT] حدود زاوية الارتفاع ومسافة الكاميرا حول المركز.
struct OrbitView {
 float azimuth=.70f,elevation=.75f,distance=148.f;
 void drag(float dx,float dy){azimuth=std::remainder(azimuth-dx,6.2831853f);elevation=std::clamp(elevation+dy,.22f,1.35f);}
 void zoom(float delta){distance=std::clamp(distance+delta,55.f,175.f);}
};
}
