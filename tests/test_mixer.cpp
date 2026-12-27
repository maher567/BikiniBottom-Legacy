#include "audio_events.hpp"
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace bb;
int main(){int n=0;auto check=[&](bool b,const char* label){++n;if(!b){std::cerr<<"FAIL "<<label<<'\n';std::exit(1);}};
 constexpr int count=sampleRate;std::vector<std::int16_t> a(count),b(count);auto rms=[](const auto& v){double sum=0;for(auto x:v)sum+=double(x)*x;return std::sqrt(sum/v.size());};
 SoundMixer base;base.render(a.data(),count,{});check(rms(a)>1500,"audible ambient signal");SoundMixer repeat;repeat.render(b.data(),count,{});check(a==b,"deterministic output");
 for(unsigned k=0;k<static_cast<unsigned>(Sound::Count);k++){SoundMixer m;MixInput in;in.events=1u<<k;m.render(b.data(),count,in);check(a!=b,"distinct event signal");}
 SoundMixer flight;MixInput in;in.rocket=true;flight.render(b.data(),count,in);check(rms(b)>rms(a),"rocket continuous sound");in.engine=5;in.grill=true;in.events=soundBit(Sound::Sale)|soundBit(Sound::Launch);flight.render(b.data(),count,in);check(rms(b)>1000,"concurrent sources");in.muted=true;flight.render(b.data(),count,in);check(std::all_of(b.end()-1000,b.end(),[](auto x){return x==0;}),"mute reaches silence");in.muted=false;flight.render(b.data(),count,in);check(rms(b)>1000,"unmute restores sound");
 SoundEvents ev;State s;check(ev.observe(s)==0,"initial state quiet");s.launched=true;check(ev.observe(s)==soundBit(Sound::Launch),"launch event once");check(ev.observe(s)==0,"no repeat launch");s.launched=false;s.sales++;s.doorOpen=true;unsigned flags=ev.observe(s);check((flags&(soundBit(Sound::Return)|soundBit(Sound::Sale)|soundBit(Sound::Door)))==(soundBit(Sound::Return)|soundBit(Sound::Sale)|soundBit(Sound::Door)),"simultaneous events retained");s.camera=1;ev.observe(s);s.player.x+=1.1f;check(ev.observe(s)&soundBit(Sound::Step),"footstep");s.player.x+=30;check(!(ev.observe(s)&soundBit(Sound::Step)),"no teleport footstep");s.parkLamp=false;s.fridgeOpen=true;s.grillOn=true;s.curtainOpen=true;s.ride=false;flags=ev.observe(s);check((flags&(soundBit(Sound::Switch)|soundBit(Sound::Fridge)|soundBit(Sound::Grill)|soundBit(Sound::Curtain)|soundBit(Sound::Ride)))==(soundBit(Sound::Switch)|soundBit(Sound::Fridge)|soundBit(Sound::Grill)|soundBit(Sound::Curtain)|soundBit(Sound::Ride)),"interaction events");
 std::cout<<n<<" mixer checks passed\n";
}
