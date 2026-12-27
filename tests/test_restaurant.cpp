#include "world.hpp"
#include <iostream>
#include <cstdlib>
using namespace bb;
int main(){int n=0;auto check=[&](bool ok,const char* name){++n;if(!ok){std::cerr<<"FAIL "<<name<<'\n';std::exit(1);}};
 auto hit=[](float x,float z,bool open=true){return blocked({x,1.7f,z},open,true);};
 check(hit(-24,25,false),"closed entrance");check(!hit(-24,25),"open entrance");check(!hit(-24,20),"central aisle");check(hit(-28,20),"table");check(hit(-20,20),"second table");check(hit(-24,14.9f),"counter");check(!hit(-19,14.9f),"kitchen passage");check(hit(-29,11.35f),"grill");check(hit(-25,11.25f),"sink");check(hit(-19,11.5f),"fridge");check(hit(-34,30),"outdoor seating");check(RestaurantLayout::inside(-24,20),"inside");check(!RestaurantLayout::inside(-24,26),"outside");check(RestaurantLayout::nearDoor(-24,27),"near entrance");check(RestaurantLayout::nearGrill(-29,13),"near grill");check(RestaurantLayout::nearFridge(-19,13.5f),"near fridge");check(RestaurantLayout::nearCash(-24,16),"near cash");
 State s;s.fridgeOpen=true;s.update(.5f);check(s.fridge==1,"fridge opens");s.fridgeOpen=false;s.update(.5f);check(s.fridge==0,"fridge closes");s.door=1;s.player={-24,1.7f,25};s.update(.5f);check(s.doorOpen&&s.door==1,"door safe");s.player={0,1.7f,0};s.doorOpen=false;s.update(.5f);check(s.door==0,"door closes");std::cout<<n<<" restaurant checks passed\n";
}
