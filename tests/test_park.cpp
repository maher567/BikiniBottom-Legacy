#include "world.hpp"
#include <cstdlib>
#include <iostream>
using namespace bb;
int main(){int n=0;auto check=[&](bool b,const char* s){++n;if(!b){std::cerr<<"FAIL "<<s<<'\n';std::exit(1);}};
 auto hit=[](float x,float z,bool open){return blocked({x,1.7f,z},true,true,open);};
 check(hit(38,-16.6f,false),"closed booth");check(!hit(38,-16.6f,true),"open booth");check(hit(36.5f,-16.6f,true),"front wall");check(hit(35.6f,-19,true),"side wall");check(hit(38,-21.3f,true),"rear wall");check(hit(38,-20.5f,true),"control desk");check(!hit(38,-18.5f,true),"interior aisle");check(!hit(19,-15,true),"walkway");check(hit(25,-26,true),"wheel base");check(hit(12,-19,true),"carousel");check(hit(35,-33,true),"swing");check(ParkLayout::inside(38,-19),"inside");check(ParkLayout::nearDoor(38,-15),"near entrance");
 State s;s.update(1);check(s.ridePhase==1,"phase advances");s.ride=false;s.update(2);check(s.ridePhase==1,"pause holds");s.ride=true;s.update(.5f);check(s.ridePhase==1.5f,"resumes");s.parkOpen=true;s.update(.5f);check(s.parkDoor==1,"opens");s.parkOpen=false;s.player={38,1.7f,-16.6f};s.update(.5f);check(s.parkOpen&&s.parkDoor==1,"safe doorway");s.player={0,1.7f,0};s.parkOpen=false;s.update(.5f);check(s.parkDoor==0,"closes");std::cout<<n<<" park checks passed\n";
}
