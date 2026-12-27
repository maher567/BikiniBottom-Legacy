#include "visual.hpp"
#include <cstdlib>
#include <iostream>
using namespace bb;
int main(){int n=0;auto check=[&](bool ok,const char* name){++n;if(!ok){std::cerr<<"FAIL "<<name<<'\n';std::exit(1);}};
 float lo=1,hi=0;for(int x=-44;x<=44;x++)for(int z=-44;z<=44;z++)for(int t=0;t<4;t++){float v=causticAlpha(x,z,t);if(!std::isfinite(v)||v<0||v>.22001f)return 1;lo=std::min(lo,v);hi=std::max(hi,v);}check(lo==0&&hi>.15f,"bounded contrast");check(causticAlpha(0,0,0)!=causticAlpha(0,0,1),"animated");check(std::abs(causticAlpha(1,2,3)-causticAlpha(1.0001f,2,3))<.001f,"continuous");check(!causticSand(0,20)&&!causticSand(20,0),"roads excluded");check(causticSand(10,10)&&!causticSand(45,10),"plateau bounds");check(contactAlpha(0)>contactAlpha(.5f)&&contactAlpha(.5f)>contactAlpha(1),"falloff");check(contactAlpha(-1)==contactAlpha(0)&&contactAlpha(2)==0,"clamp");std::cout<<n<<" visual checks passed\n";
}
