#include "world.hpp"
#include <cstdlib>
#include <iostream>
using namespace bb;
int main(){int n=0;auto check=[&](bool ok,const char* msg){++n;if(!ok){std::cerr<<"FAIL "<<msg<<'\n';std::exit(1);}};
 check(HarborLayout::navigable(17,23),"spawn");check(!HarborLayout::navigable(26,24),"pier");check(!HarborLayout::navigable(35,27),"pink vessel");check(!HarborLayout::navigable(16,37),"teal vessel");check(!HarborLayout::navigable(10,23),"boundary");check(HarborLayout::officeBlocked(8.65f,8),"office wall");check(!HarborLayout::officeBlocked(11,9.7f),"office entry");check(HarborLayout::officeBlocked(11,6.7f),"office desk");
 Submersible s;for(int i=0;i<20;i++)s.drive(.05f,1,0,0);check(s.z>23&&s.speed>0,"forward");float z=s.z;for(int i=0;i<60;i++)s.drive(.05f,1,0,0);check(s.z<32&&HarborLayout::navigable(s.x,s.z),"obstacle stops");for(int i=0;i<40;i++)s.drive(.05f,-1,0,0);check(s.z<z+6&&s.speed<0,"reverse");float a=s.yaw;s.drive(.05f,0,1,0);check(s.yaw!=a,"steer");for(int i=0;i<300;i++)s.drive(.05f,0,0,1);check(s.y==HarborLayout::maxAltitude,"depth upper");for(int i=0;i<300;i++)s.drive(.05f,0,0,-1);check(s.y==2.2f,"depth lower");check(std::abs(s.propeller)<=180,"phase bounded");std::cout<<n<<" harbor checks passed\n";
}
