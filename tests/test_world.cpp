#include "world.hpp"
#undef NDEBUG
#include <cassert>
#include <iostream>
using namespace bb;
int main(){assert(std::abs(rocket(0).x-31)<1e-5);assert(rocket(1).y>rocket(0).y);assert(rocket(pi/3.6f).x>33.4f);assert(rocket(-1).y==rocket(0).y);assert(rocket(20).y==rocket(12).y);assert(blocked({-24,1,25},false));assert(!blocked({-24,1,25},true));assert(blocked({-31.8f,1,15},true));assert(blocked({49,1,0},true));assert(!blocked({0,1,0},false));State s;s.doorOpen=true;s.update(.5f);assert(s.door==1);s.doorOpen=false;s.update(.5f);assert(s.door==0);s.launched=true;s.update(13);assert(!s.launched&&s.rocketTime==0);auto v=forward(0);assert(v.z==-1);std::cout<<"14 assertions passed: rocket, collision, door animation, camera direction.\n";}
