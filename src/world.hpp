#pragma once
#include <cmath>
#include <algorithm>
#include "collision.hpp"
#include "home_layout.hpp"
#include "restaurant_layout.hpp"
#include "park_layout.hpp"
#include "harbor_layout.hpp"
#include "interaction.hpp"
#include "terrain.hpp"
#include "visual.hpp"
namespace bb {
constexpr float pi=3.14159265358979323846f;
struct Vec { float x=0,y=0,z=0; Vec operator+(Vec b)const{return{x+b.x,y+b.y,z+b.z};} Vec operator-(Vec b)const{return{x-b.x,y-b.y,z-b.z};} Vec operator*(float s)const{return{x*s,y*s,z*s};} };
// [DIRECTION] تحويل زاوية yaw والميل إلى متجه اتجاه ثلاثي الأبعاد.
inline Vec forward(float yaw,float pitch=0){return{std::sin(yaw)*std::cos(pitch),std::sin(pitch),-std::cos(yaw)*std::cos(pitch)};}
// [ROCKET_PATH] 2.5 سعة التذبذب، 1.8 التردد الزاوي، 3.5 سرعة الصعود، 12 مدة الرحلة.
inline Vec rocket(float t){t=std::clamp(t,0.f,12.f);return {31.f+2.5f*std::sin(1.8f*t),.65f+3.5f*t,-1.f};}
// [PATROL] حركة القارب الجيبية؛ يتوقف عند اعتراض اللاعب لمساره.
inline Vec patrol(float t){return{44.f,1.45f,29.f+5.f*std::sin(.45f*t)};}
inline bool patrolBlocked(float x,float z,float bottom,float phase){Vec b=patrol(phase);return overlapHeight(bottom,bottom+1.85f,b.y-.55f,b.y+1.92f)&&diskBox(x,z,.35f,b.x-.85f,b.x+.85f,b.z-1.7f,b.z+1.7f);}
inline float advancePatrol(float phase,float dt,float x,float z,float bottom,bool playerPresent){
 dt=std::clamp(dt,0.f,.25f);int n=std::max(1,int(std::ceil(dt/.025f)));dt/=n;
 for(int i=0;i<n;i++){float next=phase+dt;if(playerPresent&&patrolBlocked(x,z,bottom,next))break;phase=next;}return phase;
}
inline float walkingFloor(float x,float z){if(x>=-46)return floorLevel(x,z);float y=Seabed::meshHeight(x,z);if(x>=-47&&std::abs(z)<4)y=std::max(y,.08f);return y;}
// [SIMULATION] الحالة المركزية: زمن الحركة، تقدم الأبواب والستائر، الإضاءة، البيع والكاميرات.
// update(dt) يحدث جميع الحركات اعتمادا على الزمن بالثواني.
struct State {float time=0,patrolTime=0,rocketTime=0,door=0,homeDoor=0,fridge=0,parkDoor=0,ridePhase=0,curtain=0,drawer=0,driverYaw=0,driverPitch=0,yaw=0,pitch=0,orbit=0.70f; bool launched=false,doorOpen=false,homeOpen=false,homeLamp=true,homeTV=false,fridgeOpen=false,grillOn=false,cashOn=true,restaurantLamp=true,parkOpen=false,lights=true,ride=true; bool mirrorOn=true,visualEffects=true,curtainOpen=false,parkLamp=true,officeLamp=true,launchView=false,chaseView=false; unsigned sales=0; float drawerTime=0; OrbitView view; int camera=2; Vec player{0,1.7f,35}; Submersible sub; void update(float dt){time+=dt;patrolTime=advancePatrol(patrolTime,dt,player.x,player.z,player.y-1.7f,camera==1);curtain=std::clamp(curtain+(curtainOpen?1.f:-1.f)*dt*1.6f,0.f,1.f);drawerTime=std::max(0.f,drawerTime-dt);drawer=std::clamp(drawer+(drawerTime>0&&cashOn?1.f:-1.f)*dt*3,0.f,1.f);if(ride)ridePhase+=dt;if(!parkOpen&&ParkLayout::inDoor(player.x,player.z))parkOpen=true;parkDoor=safeSlide(parkDoor,parkOpen,dt,player.x,player.z,38,-16.65f,.45f,.9f,.17f);if(launched){rocketTime+=dt;if(rocketTime>=12){rocketTime=0;launched=false;}}if(!doorOpen&&RestaurantLayout::inDoor(player.x,player.z))doorOpen=true;door=safeLeafStep(door,doorOpen,dt,player.x,player.z,-25.5f,25,3,-95);fridge=safeLeafStep(fridge,fridgeOpen,dt,player.x,player.z,-20.1f,12.25f,2.2f,88);if(!homeOpen&&HomeLayout::doorway(player.x-HomeLayout::x,player.z-HomeLayout::z))homeOpen=true;homeDoor=safeSlide(homeDoor,homeOpen,dt,player.x,player.z,-31,-23.53f,.68f,1.36f,.16f);}};
struct Rect{float x0,x1,z0,z1;bool contains(Vec p,float r=.35f)const{return diskBox(p.x,p.z,r,x0,x1,z0,z1);}};
inline bool blocked(Vec p,bool doorOpen,bool homeOpen=false,bool parkOpen=false){if(HarborLayout::officeBlocked(p.x,p.z))return true;if(ParkLayout::blocked(p.x,p.z,parkOpen))return true;if(RestaurantLayout::furniture(p.x,p.z)||HomeLayout::blocked(p.x,p.z,homeOpen))return true;if(p.x<-65||p.x>46||std::abs(p.z)>46)return true; // Restaurant walls, doorway faces +Z.
 for(Rect r: {Rect{-32,-31.5f,10,25},Rect{-16.5f,-16,10,25},Rect{-32,-16,10,10.5f},Rect{-32,-25.5f,24.5f,25},Rect{-22.5f,-16,24.5f,25}})if(r.contains(p))return true;
 return !doorOpen&&Rect{-25.5f,-22.5f,24.5f,25}.contains(p);}
// [PLAYER_COLLISION] فحص عوائق المشي الثابتة والمتحركة وأوراق الأبواب.
inline bool blockedForState(Vec p,const State& s){
 if(sceneryBlocked(p.x,p.z)||Seabed::trenchBlocked(p.x,p.z)||Seabed::teapotBlocked(p.x,p.z))return true;
 if(blocked(p,s.door>.9f,s.homeDoor>.9f,s.parkDoor>.9f))return true;
 if(slidingLeaves(p.x,p.z,-31,-23.53f,.68f,1.36f,s.homeDoor,.16f)||slidingLeaves(p.x,p.z,38,-16.65f,.45f,.9f,s.parkDoor,.17f))return true;
 if(nearLeaf(p.x,p.z,-25.5f,25,3,-s.door*95)||nearLeaf(p.x,p.z,-20.1f,12.25f,2.2f,s.fridge*88))return true;
 if(std::hypot(p.x+18,p.z+30)<4.45f||std::hypot(p.x+10.8f,p.z+20)<3.4f||std::hypot(p.x-31,p.z+1)<3.65f)return true;
 for(float x:{-35.f,-23.f,-13.f})if(std::hypot(p.x-x,p.z+21)<.65f)return true;
 if(std::hypot(p.x-s.sub.x,p.z-s.sub.z)<2.9f&&overlapHeight(p.y-1.7f,p.y+.15f,s.sub.y-1.25f,s.sub.y+2.f))return true;
 return std::hypot(p.x-35,p.z-27)<2.8f||std::hypot(p.x-16,p.z-37)<2.8f||patrolBlocked(p.x,p.z,p.y-1.7f,s.patrolTime);
}
// [WALK] تقسيم المسافة وفحص X ثم Z للسماح بالانزلاق بمحاذاة الحائط.
inline void walk(State& s,Vec delta){
 const int n=std::max(1,int(std::ceil(std::hypot(delta.x,delta.z)/.15f)));
 delta=delta*(1.f/n);
 for(int i=0;i<n;i++){Vec p=s.player;p.x+=delta.x;p.y=1.7f+walkingFloor(p.x,p.z);if(!blockedForState(p,s))s.player=p;p=s.player;p.z+=delta.z;p.y=1.7f+walkingFloor(p.x,p.z);if(!blockedForState(p,s))s.player=p;}
}
}
