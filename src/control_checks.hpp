#pragma once
#include "controls.hpp"
#include <ostream>
namespace bb {
// Same controller as the interactive executable: no direct player positioning in these scenarios.
inline int runControlChecks(std::ostream& out){
 State s;Controls c;int n=0,fail=0;
 auto check=[&](bool ok,const char* label){++n;out<<(ok?"PASS ":"FAIL ")<<label<<'\n';if(!ok)++fail;};
 auto tap=[&](unsigned char k){auto cmd=c.set(s,k,true);c.set(s,k,false);return cmd;};
 auto wait=[&](int ticks){for(int i=0;i<ticks;i++)c.advance(s,.025f);};
 auto hold=[&](unsigned char k,int ticks){c.set(s,k,true);wait(ticks);c.set(s,k,false);};
 tap('1');check(s.camera==1,"walk mode");tap('2');check(s.camera==2,"orbit mode");tap('3');check(s.camera==3,"driver mode");
 float z=s.sub.z;hold('W',40);check(s.sub.z>z+1&&s.sub.speed>0,"uppercase forward submarine");float a=s.sub.yaw;hold(Controls::Right,15);check(s.sub.yaw!=a,"arrow steering");float y=s.sub.y;hold('Q',20);check(s.sub.y>y,"rise");hold('Z',20);check(s.sub.y<y+.1f,"dive");tap('8');check(s.sub.z==23&&s.sub.speed==0,"sub reset");hold(Controls::Up,40);check(s.sub.z>24,"arrow throttle");hold('s',100);check(s.sub.speed<0&&s.sub.z<24,"reverse");
 tap('4');check(s.camera==1&&!blockedForState(s.player,s),"restaurant spawn clear");hold('w',25);check(s.player.z>25,"closed door blocks walk");tap('E');wait(25);check(s.door>.99f,"door opens from close outside");hold(Controls::Up,59);check(RestaurantLayout::inside(s.player.x,s.player.z)&&s.player.z<17.2f,"walk through restaurant door to register");tap('C');check(!s.cashOn,"register toggle");tap('F');check(!s.restaurantLamp,"restaurant light toggle");
 hold('D',34);hold('w',16);check(s.player.x>-20&&s.player.z<14.2f,"walk around counter into kitchen");hold('s',5);tap('H');wait(25);check(s.fridge>.99f,"fridge opens from kitchen");tap('H');wait(25);check(s.fridge<.01f,"fridge closes");hold('w',8);hold('A',61);check(s.player.x<-27,"walk across kitchen");tap('G');check(s.grillOn,"grill toggle");
 tap('5');check(!blockedForState(s.player,s),"home spawn clear");tap('e');wait(25);hold('w',24);check(HomeLayout::inside(s.player.x,s.player.z),"walk into pineapple");tap('T');check(s.homeTV,"TV toggle");tap('F');check(!s.homeLamp,"home light toggle");tap('M');check(!s.mirrorOn,"mirror toggle");
 tap('6');check(!blockedForState(s.player,s),"park spawn clear");tap('E');wait(25);hold(Controls::Up,23);check(ParkLayout::inside(s.player.x,s.player.z),"walk into park booth");tap('P');check(!s.ride,"rides pause");float phase=s.ridePhase;wait(10);check(s.ridePhase==phase,"pause holds phase");tap('P');wait(10);check(s.ridePhase>phase,"rides resume");
 tap('7');check(!blockedForState(s.player,s),"harbor spawn clear");hold('w',18);check(s.player.z<9.3f&&s.player.z>7.55f,"walk into harbor office");tap('R');wait(10);check(s.launched&&s.rocketTime>0,"rocket launch");tap('L');check(!s.lights,"extra lights toggle");tap('V');check(!s.visualEffects,"effects toggle");check(tap('B')==Command::Audio,"audio command");
 c.set(s,'v',true);bool v=s.visualEffects;c.set(s,'V',true);check(s.visualEffects==v,"held toggle fires once");c.set(s,'V',false);tap('V');check(s.visualEffects!=v,"release permits new toggle");tap('2');float distance=s.view.distance;tap('+');check(s.view.distance<distance,"zoom in");tap('-');check(s.view.distance==distance,"zoom out");check(tap(27)==Command::Quit,"quit command");
 tap('8');z=s.sub.z;c.set(s,'w',true);c.clear();wait(20);check(s.sub.z==z,"clear held input");
 out<<n-fail<<'/'<<n<<" control checks passed\n";return fail?1:0;
}
}
