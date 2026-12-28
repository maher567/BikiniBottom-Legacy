#pragma once
#include "world.hpp"
#include "audio_mixer.hpp"
namespace bb {
// [AUDIO_EVENTS] مقارنة الحالة الحالية والسابقة لتوليد مؤثر لكل تغير مرة واحدة.
class SoundEvents {
 State prev_{};bool ready_=false;float distance_=0;
public:
 unsigned observe(const State& s){
  if(!ready_){prev_=s;ready_=true;return s.launched?soundBit(Sound::Launch):0;}
  unsigned e=0;auto add=[&](Sound a,bool changed){if(changed)e|=soundBit(a);};
  add(Sound::Launch,s.launched&&!prev_.launched);add(Sound::Return,!s.launched&&prev_.launched);
  add(Sound::Door,s.doorOpen!=prev_.doorOpen||s.homeOpen!=prev_.homeOpen||s.parkOpen!=prev_.parkOpen);
  add(Sound::Sale,s.sales!=prev_.sales);add(Sound::Fridge,s.fridgeOpen!=prev_.fridgeOpen);add(Sound::Grill,s.grillOn!=prev_.grillOn);add(Sound::Curtain,s.curtainOpen!=prev_.curtainOpen);add(Sound::Ride,s.ride!=prev_.ride);
  add(Sound::Switch,s.cashOn!=prev_.cashOn||s.homeTV!=prev_.homeTV||s.homeLamp!=prev_.homeLamp||s.restaurantLamp!=prev_.restaurantLamp||s.parkLamp!=prev_.parkLamp||s.officeLamp!=prev_.officeLamp||s.lights!=prev_.lights);
  float d=std::hypot(s.player.x-prev_.player.x,s.player.z-prev_.player.z);if(s.camera==1&&prev_.camera==1&&d<2){distance_+=d;if(distance_>=1){add(Sound::Step,true);distance_-=1;}}else distance_=0;
  prev_=s;return e;
 }
};
}
