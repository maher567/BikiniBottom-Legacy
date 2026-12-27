#include "world.hpp"
#include <iostream>
using namespace bb;
int main(){int n=0;auto check=[&](bool b,const char* name){++n;if(!b){std::cerr<<"FAIL "<<name<<'\n';std::exit(1);}};
 auto hit=[](float x,float z,bool open){return blocked({HomeLayout::x+x,1.7f,HomeLayout::z+z},true,open);};
 check(hit(0,4.6f,false),"closed door");check(!hit(0,4.6f,true),"open doorway");check(hit(4.7f,0,true),"wall");check(hit(1.5f,4.45f,true),"door jamb");check(hit(-2.5f,1,true),"couch");check(hit(2.4f,-1.4f,true),"bed");check(hit(-2,-2.2f,true),"kitchen");check(hit(2.4f,1.6f,true),"TV console");check(hit(0,-.4f,true),"table");check(!hit(0,2.5f,true),"clear aisle");check(!hit(0,5.4f,false),"outside");
 State s;s.homeOpen=true;s.update(.5f);check(s.homeDoor==1,"opens");s.homeOpen=false;s.player={HomeLayout::x,1.7f,HomeLayout::z+4.6f};s.update(.5f);check(s.homeOpen&&s.homeDoor==1,"no closing on player");s.player={0,1.7f,0};s.homeOpen=false;s.update(.5f);check(s.homeDoor==0,"closes");check(HomeLayout::inside(-31,-28),"inside");check(!HomeLayout::inside(-31,-20),"outside interior");check(HomeLayout::nearDoor(-31,-22),"near door");check(!HomeLayout::nearDoor(0,0),"far door");
 std::cout<<n<<" home checks passed\n";
}
