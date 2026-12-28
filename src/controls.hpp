#pragma once
#include "world.hpp"
#include <array>
namespace bb {
enum class Command { None, Audio, Quit };
// [CTRL] وحدة التحكم: حالة المفاتيح، أوامر التفاعل وتحديث الحركة.
class Controls {
 std::array<bool,256> held_{};
 bool down(unsigned char k)const{return held_[k];}
 void visit(State& s,Vec p,const char* message){s.camera=1;p.y=1.7f+walkingFloor(p.x,p.z);s.player=p;s.yaw=0;s.pitch=0;hint=message;}
public:
 static constexpr unsigned char Up=128,Down=129,Left=130,Right=131;
 const char* hint="1 walk | 2 orbit | 3 drive | 4-7 visit | 8 reset sub";
 static unsigned char normalize(unsigned char k){return k>='A'&&k<='Z'?static_cast<unsigned char>(k-'A'+'a'):k;}
 void clear(){held_.fill(false);}
 Command set(State& s,unsigned char raw,bool pressed){
  const auto k=normalize(raw);const bool rising=pressed&&!held_[k];held_[k]=pressed;if(!rising)return Command::None;
  switch(k){
   // [CAMERA] أوضاع الكاميرا والانتقال إلى مداخل المناطق.
   case '0':visit(s,{-51,1.7f,4},"Trench: W descends along seabed; 4-7 return to city");s.yaw=-pi/2;break;
   case '1':s.camera=1;hint="Walk: WASD or arrows; drag mouse";break;
   case '2':s.camera=2;s.launchView=false;hint="Orbit: drag mouse; +/- zoom";break;
   case '3':s.camera=3;s.chaseView=false;s.driverYaw=s.driverPitch=0;hint="Driver: W/S or arrows, A/D steer, Q/Z depth; 8 reset";break;
   case '4':visit(s,{-24,1.7f,28.2f},"Restaurant: E open door, then W/Up");break;
   case '5':visit(s,{-31,1.7f,-21.4f},"Pineapple: E open door, then W/Up");break;
   case '6':visit(s,{38,1.7f,-14.4f},"Park booth: E open door, then W/Up");break;
   case '7':visit(s,{11,1.7f,11.2f},"Harbor office: W/Up to enter");break;
   case '8':s.sub=Submersible{};s.camera=3;s.chaseView=false;s.driverYaw=s.driverPitch=0;hint="Submarine reset; W/Up to accelerate";break;
   case '9':s.camera=2;s.launchView=true;hint="Rocket tracking view: R launch; 2 city orbit";break;
   case 'k':if(s.camera==3){s.chaseView=!s.chaseView;hint=s.chaseView?"External driver view (K returns to cockpit)":"Cockpit view";}break;
   // [DOORS] لا يسمح بالتفاعل مع الباب إلا عند الاقتراب منه.
   case 'e':
    hint="E: approach a door in walk mode";if(s.camera!=1)break;
    if(HomeLayout::nearDoor(s.player.x,s.player.z)){s.homeOpen=!s.homeOpen;hint=s.homeOpen?"Home door opening":"Home door closing";}
    else if(ParkLayout::nearDoor(s.player.x,s.player.z)){s.parkOpen=!s.parkOpen;hint=s.parkOpen?"Booth door opening":"Booth door closing";}
    else if(RestaurantLayout::nearDoor(s.player.x,s.player.z)){s.doorOpen=!s.doorOpen;hint=s.doorOpen?"Restaurant door opening":"Restaurant door closing";}
    break;
   // [LIGHTS] تبديل مصباح الغرفة التي يوجد فيها اللاعب.
   case 'f':hint="F: enter a furnished room";if(s.camera==1&&HomeLayout::inside(s.player.x,s.player.z)){s.homeLamp=!s.homeLamp;hint=s.homeLamp?"Home light on":"Home light off";}else if(s.camera==1&&RestaurantLayout::inside(s.player.x,s.player.z)){s.restaurantLamp=!s.restaurantLamp;hint=s.restaurantLamp?"Restaurant light on":"Restaurant light off";}else if(s.camera==1&&ParkLayout::inside(s.player.x,s.player.z)){s.parkLamp=!s.parkLamp;hint=s.parkLamp?"Booth light on":"Booth light off";}else if(s.camera==1&&s.player.x>8.8f&&s.player.x<13.2f&&s.player.z>6.1f&&s.player.z<9.5f){s.officeLamp=!s.officeLamp;hint=s.officeLamp?"Office light on":"Office light off";}break;
   // [TV] تبديل شاشة التلفاز داخل الأناناس.
   case 't':hint="T: enter pineapple";if(s.camera==1&&HomeLayout::inside(s.player.x,s.player.z)){s.homeTV=!s.homeTV;hint=s.homeTV?"TV on":"TV off";}break;
   // [KITCHEN] الشواية والثلاجة: شروط القرب والموقع الداخلي.
   case 'g':hint="G: approach grill inside kitchen";if(s.camera==1&&RestaurantLayout::inside(s.player.x,s.player.z)&&RestaurantLayout::nearGrill(s.player.x,s.player.z)){s.grillOn=!s.grillOn;hint=s.grillOn?"Grill on":"Grill off";}break;
   case 'h':hint="H: approach fridge inside kitchen";if(s.camera==1&&RestaurantLayout::inside(s.player.x,s.player.z)&&RestaurantLayout::nearFridge(s.player.x,s.player.z)){s.fridgeOpen=!s.fridgeOpen;hint=s.fridgeOpen?"Fridge opening":"Fridge closing";}break;
   // [REGISTER] طاقة الكاشير، الستائر، والبيع التجريبي (J).
   case 'c':hint="C: approach register inside restaurant";if(s.camera==1&&RestaurantLayout::inside(s.player.x,s.player.z)&&RestaurantLayout::nearCash(s.player.x,s.player.z)){s.cashOn=!s.cashOn;hint=s.cashOn?"Register on":"Register off";}break;
   case 'u':hint="U: enter restaurant";if(s.camera==1&&RestaurantLayout::inside(s.player.x,s.player.z)){s.curtainOpen=!s.curtainOpen;hint=s.curtainOpen?"Curtains opening":"Curtains closing";}break;
   case 'j':hint="J: powered register nearby required";if(s.camera==1&&RestaurantLayout::inside(s.player.x,s.player.z)&&RestaurantLayout::nearCash(s.player.x,s.player.z)&&s.cashOn&&s.drawerTime<=0){++s.sales;s.drawerTime=2.5f;hint="Demo sale recorded: 5 coins";}break;
   case 'v':s.visualEffects=!s.visualEffects;hint=s.visualEffects?"Effects on":"Effects off";break;
   case 'b':hint="Audio toggled";return Command::Audio;
   case 'm':s.mirrorOn=!s.mirrorOn;hint=s.mirrorOn?"Mirror on":"Mirror off";break;
   case '+':case '=':s.view.zoom(-8);break;
   case '-':s.view.zoom(8);break;
   // [ROCKET] بدء رحلة الصاروخ؛ لا يعاد تشغيلها أثناء الطيران.
   case 'r':if(!s.launched){s.launched=true;s.rocketTime=0;hint="Rocket launched: 9 tracking view";}else hint="Rocket already in flight";break;
   case 'l':s.lights=!s.lights;hint=s.lights?"Extra lights on":"Extra lights off";break;
   case 'p':s.ride=!s.ride;hint=s.ride?"Rides running":"Rides paused";break;
   case 27:return Command::Quit;
  }return Command::None;
 }
 // [MOUSE] حساسية النظر وحدود الميل؛ لا يغير النظر اتجاه قيادة الغواصة.
 void look(State& s,float dx,float dy){if(s.camera==2)s.view.drag(dx,dy);else if(s.camera==1){s.yaw=std::remainder(s.yaw+dx,2*pi);s.pitch=std::clamp(s.pitch-dy,-1.3f,1.3f);}else if(s.camera==3){s.driverYaw=std::clamp(s.driverYaw+dx,-.55f,.55f);s.driverPitch=std::clamp(s.driverPitch-dy,-.32f,.32f);}}
 // [MOVEMENT] حساب اتجاه الحركة وتجزئة الزمن. الرقم 6 هو سرعة المشي.
 void advance(State& s,float dt){
  // Simulate short steps even when a software-rendered frame takes longer than 50 ms.
  dt=std::clamp(dt,0.f,.25f);const int n=std::max(1,int(std::ceil(dt/.025f)));dt/=n;
  const float f=float(down('w')||down(Up))-float(down('s')||down(Down));
  const float r=float(down('d')||down(Right))-float(down('a')||down(Left));
  for(int i=0;i<n;i++){s.update(dt);if(s.camera==1){Vec v=forward(s.yaw)*f+Vec{std::cos(s.yaw),0,std::sin(s.yaw)}*r;float len=std::hypot(v.x,v.z);if(len>0)walk(s,v*(6*dt/len));}
   else if(s.camera==3)s.sub.drive(dt,f,r,float(down('q'))-float(down('z')));
   else if(s.camera==2)s.orbit+=r*dt;
  }
 }
};
}
