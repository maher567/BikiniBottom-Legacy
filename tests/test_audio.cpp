#include "audio.hpp"
#include <cstdlib>
#include <iostream>
using namespace bb;
int main(){int n=0;auto check=[&](bool ok,const char* msg){++n;if(!ok){std::cerr<<"FAIL "<<msg<<'\n';std::exit(1);}};
 check(audioZone(0,0,1)==AudioZone::Ocean,"central");check(audioZone(-31,-28,1)==AudioZone::Homes,"homes");check(audioZone(-24,20,1)==AudioZone::Restaurant,"restaurant");check(audioZone(25,-26,1)==AudioZone::Park,"park");check(audioZone(25,26,1)==AudioZone::Harbor,"harbor");check(audioZone(0,0,3)==AudioZone::Harbor,"driver");check(audioZone(-31,-28,2)==AudioZone::Ocean,"orbit");
 ZoneSelector s;check(s.update(AudioZone::Park,.05f)==AudioZone::Ocean,"debounce");for(int i=0;i<6;i++)s.update(AudioZone::Park,.1f);check(s.update(AudioZone::Park,.05f)==AudioZone::Park,"transition");check(s.update(AudioZone::Ocean,.05f)==AudioZone::Park,"brief exit");
 auto a=ambientWave(AudioZone::Ocean),b=ambientWave(AudioZone::Park);check(a.size()==44+22050*4*2,"wave size");check(a[0]=='R'&&a[8]=='W'&&a[36]=='d',"wave header");check(a!=b,"different zones");check(a==ambientWave(AudioZone::Ocean),"deterministic");int peak=0;for(size_t i=44;i<a.size();i+=2){int v=a[i]+256*a[i+1];if(v>=32768)v-=65536;peak=std::max(peak,std::abs(v));}check(peak>0&&peak<3000,"low volume");std::cout<<n<<" audio checks passed\n";
}
