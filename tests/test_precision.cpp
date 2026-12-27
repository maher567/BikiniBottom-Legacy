#include "controls.hpp"
#include <cstdlib>
#include <iostream>
using namespace bb;
int main(){int n=0;auto check=[&](bool b,const char* name){++n;if(!b){std::cerr<<"FAIL "<<name<<'\n';std::exit(1);}};
 check(diskBox(.2f,.2f,.35f,0,1,0,1),"inside box");check(!diskBox(-.3f,-.3f,.35f,0,1,0,1),"rounded corner clears");check(diskBox(-.2f,-.2f,.35f,0,1,0,1),"rounded corner hits");
 check(slidingLeaves(0,0,0,0,.68f,1.36f,0,.16f),"closed sliding leaves");check(!slidingLeaves(0,0,0,0,.68f,1.36f,1,.16f),"open sliding gap");check(slidingLeaves(1.5f,0,0,0,.68f,1.36f,.6f,.16f),"actual moving leaf");
 bool open=false;float v=safeSlide(1,open,.5f,0,0,0,0,.68f,1.36f,.16f);check(v==1&&open,"closing sweep protects player");open=false;check(safeSlide(1,open,.5f,0,2,0,0,.68f,1.36f,.16f)==0,"clear door closes");
 State s;check(blockedForState({-5.5f,1.7f,10},s),"street lamp");check(blockedForState({6.2f,1.7f,6.2f},s),"bollard");check(blockedForState({12,1.7f,-9},s),"bench");check(blockedForState({39,1.7f,19},s),"buoy");check(blockedForState({11.5f,1.7f,14},s),"pier rope");check(!sceneryBlocked(24.85f,14),"pier rope opening");check(blockedForState({46,1.7f,0},s),"rim rock");
 check(!HarborLayout::navigable(26,24,2.5f),"low pier collision");check(HarborLayout::navigable(26,24,6),"clear high pier crossing");check(!HarborLayout::navigable(35,27,3),"vessel collision");check(HarborLayout::navigable(35,27,7),"clear above vessel");check(!HarborLayout::navigable(39,19,2.5f),"buoy collision");
 Submersible sub;sub.x=26;sub.z=24;sub.y=6;for(int i=0;i<100;i++)sub.drive(.05f,0,0,-1);check(sub.y>=3.44f&&sub.y<3.56f,"cannot descend into pier");sub.x=35;sub.z=27;sub.y=7;for(int i=0;i<100;i++)sub.drive(.05f,0,0,-1);check(sub.y>=5.44f&&sub.y<5.56f,"cannot descend into vessel");
 sub.x=17;sub.z=23;sub.y=7;sub.yaw=1.5707963f;for(int i=0;i<65;i++)sub.drive(.05f,1,0,0);check(sub.x>27,"drive above pier");
 s.sub.y=7;check(!blockedForState({17,1.7f,23},s),"walking beneath high sub");s.sub.y=2.5f;check(blockedForState({17,1.7f,23},s),"walking blocked by low sub");
 Controls c;c.set(s,'4',true);c.set(s,'4',false);s.door=1;s.doorOpen=true;walk(s,{0,0,-6});check(s.player.z<24&&std::abs(s.player.y-2.1f)<.001f,"eye follows restaurant floor");check(std::abs(floorLevel(26,21)-.8f)<.001f,"pier height");check(std::abs(floorLevel(-31,-25)-.16f)<.001f,"home height");
 std::cout<<n<<" precision checks passed\n";
}
