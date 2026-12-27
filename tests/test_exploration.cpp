#include "controls.hpp"
#include <cstdlib>
#include <iostream>
using namespace bb;
int main(){int n=0;auto check=[&](bool b,const char* msg){++n;if(!b){std::cerr<<"FAIL "<<msg<<'\n';std::exit(1);}};
 check(std::abs(Seabed::meshHeight(-56,4)-Seabed::height(-56,4))<.001f,"grid vertex exact");check(std::abs(Seabed::meshHeight(-55,5)-.5f*(Seabed::height(-56,4)+Seabed::height(-54,6)))<.001f,"triangle diagonal interpolation");
 State s;Controls c;c.set(s,'0',true);c.set(s,'0',false);check(s.camera==1&&s.player.x==-51&&!blockedForState(s.player,s),"trench shortcut clear");float y=s.player.y;c.set(s,'w',true);for(int i=0;i<34;i++)c.advance(s,.025f);c.set(s,'w',false);check(s.player.x<-55.9f&&s.player.y<y-2,"descend trench via controller");check(std::abs(s.player.y-1.7f-Seabed::meshHeight(s.player.x,s.player.z))<.001f,"eye follows rendered terrain");walk(s,{-50,0,0});check(s.player.x>=-65&&s.player.x<-64,"trench boundary");c.set(s,'4',true);check(s.player.x==-24&&s.camera==1,"return to city");
 check(blockedForState({-53,1.7f+walkingFloor(-53,7.5f),7.5f},s),"trench rock collision");check(!Seabed::trenchBlocked(-56,4),"trench path clear");check(Seabed::trenchBlocked(-58,9.5f),"trench beacon collision");
 check(patrolBlocked(44,29,.14f,0),"boat hull blocks player");check(!patrolBlocked(44,29,5,0),"above patrol clears");check(!patrolBlocked(42,29,.14f,0),"clear beside hull");float phase=0;for(int i=0;i<40;i++)phase=advancePatrol(phase,.025f,44,32,.14f,true);check(phase>0&&phase<1,"patrol stops before player");check(!patrolBlocked(44,32,.14f,phase),"no patrol overlap");float resumed=advancePatrol(phase,.25f,40,32,.14f,true);check(resumed>phase,"patrol resumes when clear");
 std::cout<<n<<" exploration checks passed\n";
}
