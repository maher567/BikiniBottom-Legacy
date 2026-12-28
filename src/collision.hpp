#pragma once
#include <algorithm>
#include <cmath>
namespace bb {
// A circular player footprint, not an inflated square at corners.
// [DISK_BOX] أقرب نقطة في المستطيل؛ الاصطدام عندما تكون المسافة أقل من نصف القطر.
inline bool diskBox(float x,float z,float r,float x0,float x1,float z0,float z1){
 float dx=x-std::clamp(x,x0,x1),dz=z-std::clamp(z,z0,z1);return dx*dx+dz*dz<r*r;
}
inline bool disks(float x,float z,float r,float cx,float cz,float cr){float dx=x-cx,dz=z-cz;return dx*dx+dz*dz<(r+cr)*(r+cr);}
inline bool overlapHeight(float low,float high,float a,float b){return low<b&&high>a;}
// Two leaves translate away from the center of a doorway; dimensions match rendering.
inline bool slidingLeaves(float x,float z,float cx,float cz,float halfWidth,float travel,float progress,float depth){
 for(int sign:{-1,1}){float c=cx+sign*(halfWidth+travel*progress);if(diskBox(x,z,.35f,c-halfWidth,c+halfWidth,cz-depth/2,cz+depth/2))return true;}return false;
}
inline bool closingSweep(float x,float z,float cx,float cz,float halfWidth,float travel,float from,float to,float depth){
 for(int sign:{-1,1}){float a=cx+sign*(halfWidth+travel*from),b=cx+sign*(halfWidth+travel*to);if(diskBox(x,z,.35f,std::min(a,b)-halfWidth,std::max(a,b)+halfWidth,cz-depth/2,cz+depth/2))return true;}return false;
}
// [SAFE_SLIDE] يمنع إغلاق الباب المنزلق إذا اعترض اللاعب طريق اللوح.
inline float safeSlide(float value,bool& open,float dt,float x,float z,float cx,float cz,float halfWidth,float travel,float depth){
 float next=std::clamp(value+(open?1.f:-1.f)*dt*2,0.f,1.f);
 if(next<value&&closingSweep(x,z,cx,cz,halfWidth,travel,value,next,depth)){open=true;return value;}return next;
}
// [SCENERY_COLLISION] إحداثيات عوائق الزينة والأرصفة والحبال.
inline bool sceneryBlocked(float x,float z){
 auto round=[&](float a,float b,float r){return disks(x,z,.35f,a,b,r);};
 auto rect=[&](float a,float b,float c,float d){return diskBox(x,z,.35f,a,b,c,d);};
 for(int i=-40;i<=40;i+=10)if(std::abs(i)>5&&(round(-5.5f,i,.12f)||round(i,5.5f,.12f)))return true;
 for(float a:{-6.2f,6.2f})for(float b:{-6.2f,6.2f})if(round(a,b,.29f))return true;
 for(float a:{9.f,15.f,22.f,29.f,36.f})if(round(a,-10,.12f))return true;
 for(float a:{12.f,29.f})if(rect(a-1.3f,a+1.3f,-9.39f,-8.625f))return true;
 for(float a:{4.7f,9.3f})if(round(a,-12,.42f))return true;
 for(float a:{11.f,39.f})for(float b:{19.f,39.f})if(round(a,b,.55f))return true;
 for(float a:{15.f,32.f})if(rect(a-.7f,a+.7f,9.5f,10.5f))return true;
 // Fence posts and horizontal ropes; match the visible opening on the pier.
 for(int i=0;i<9;i++){float a=10+i*3.3f;if(round(a,14,.22f))return true;if(i<8&&i!=4&&rect(a,a+3.3f,13.945f,14.055f))return true;}
 for(int i=0;i<32;i++){float a=i*6.28318530718f/32;if(round(48*std::cos(a),48*std::sin(a),2.1f))return true;}
 return false;
}
// [FLOOR] ارتفاعات أرضيات الغرف والأرصفة والطرق.
inline float floorLevel(float x,float z){
 if(x>-32&&x<-16&&z>10&&z<25)return .4f;
 if(std::hypot(x+31,z+28)<4.7f)return .16f;
 if(x>35.5f&&x<40.5f&&z>-21.5f&&z<-16.5f)return .4f;
 if(x>8.5f&&x<13.5f&&z>5.8f&&z<9.8f)return .4f;
 if((x>9.43f&&x<38.17f&&z>10&&z<14)||(x>24.35f&&x<27.65f&&z>13.41f&&z<33.34f))return .8f;
 if(x>8.5f&&x<39.5f&&z>-39.5f&&z<-12.5f)return .26f;
 if(std::abs(x)<4||std::abs(z)<4)return .08f;
 if(x>4&&x<46&&z>9&&z<43)return .14f;
 return 0;
}
}
