#include "world.hpp"
#include <cstdlib>
#include <iostream>
using namespace bb;
int main(){int n=0;auto check=[&](bool ok,const char* msg){++n;if(!ok){std::cerr<<"FAIL "<<msg<<'\n';std::exit(1);}};
 check(nearLeaf(-24,25,-25.5f,25,3,0),"closed leaf");check(!nearLeaf(-24,25,-25.5f,25,3,95),"open leaf");check(sweptLeaf(-24,26.5f,-25.5f,25,3,0,95),"sweep");
 bool target=true;float x=safeLeafStep(0,target,.5f,-24,26.5f,-25.5f,25,3,95);check(x==0&&!target,"blocked sweep");target=true;check(safeLeafStep(0,target,.5f,0,0,-25.5f,25,3,95)==1,"free swing");
 State s;check(blockedForState({-18,1.7f,-30},s),"stone");check(blockedForState({-10.8f,1.7f,-20},s),"shell");check(blockedForState({31,1.7f,-1},s),"launch platform");check(blockedForState({17,1.7f,23},s),"submarine");check(!blockedForState({0,1.7f,0},s),"road");
 s.player={-24,1.7f,27};walk(s,{0,0,-8});check(s.player.z>25,"no tunneling through closed door");s.door=1;walk(s,{0,0,-5});check(s.player.z<24,"open passage");
 OrbitView v;v.drag(100,100);check(v.elevation==1.35f,"upper elevation");v.drag(0,-100);check(v.elevation==.22f,"lower elevation");v.zoom(-1000);check(v.distance==55,"near zoom");v.zoom(1000);check(v.distance==175,"far zoom");std::cout<<n<<" interaction checks passed\n";
}
