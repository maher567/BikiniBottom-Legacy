#include "world.hpp"
#include <cstdlib>
#include <iostream>
using namespace bb;
int main(){int n=0;auto check=[&](bool ok,const char* name){++n;if(!ok){std::cerr<<"FAIL "<<name<<'\n';std::exit(1);}};
 for(Vec p: {Vec{0,0,0},Vec{-31,0,-28},Vec{-24,0,20},Vec{38,0,-19},Vec{25,0,26},Vec{46,0,46}})check(std::abs(Seabed::height(p.x,p.z)+.06f)<1e-5,"flat occupied zone");
 check(Seabed::height(-56,0)<-6,"trench depth");check(std::abs(Seabed::height(46.01f,0)-Seabed::height(46,0))<.01f,"continuous plateau");
 for(int x=-68;x<=68;x+=4)for(int z=-68;z<=68;z+=4){float h=Seabed::height(x,z);if(!std::isfinite(h)||h< -12||h>3){std::cerr<<"invalid terrain\n";return 1;}}check(true,"finite bounded mesh");
 State s;check(blockedForState({-39,1.7f,-12},s),"teapot footprint");check(!blockedForState({-39,1.7f,-6},s),"nearby approach");std::cout<<n<<" terrain checks passed\n";
}
