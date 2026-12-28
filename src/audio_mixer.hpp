#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
namespace bb {
constexpr int sampleRate=22050;
enum class Sound { Launch, Return, Door, Sale, Switch, Fridge, Grill, Curtain, Ride, Step, Count };
constexpr unsigned soundBit(Sound s){return 1u<<static_cast<unsigned>(s);}
struct MixInput {int zone=0;bool muted=false,rocket=false,grill=false;float engine=0;unsigned events=0;};
// [SOUND_MIX] توليد أصوات PCM أصلية ومزج الخلفية والمؤثرات بمستوى آمن رقميا.
class SoundMixer {
 std::array<int,static_cast<unsigned>(Sound::Count)> age_{};
 std::uint32_t rng_=0x12345678u;float noise_=0,phase_=0,frequency_=28,rocketGain_=0,engineGain_=0,grillGain_=0,master_=0;
 static constexpr float tau=6.28318530718f;
 static constexpr float lengths[]={1.4f,.65f,.55f,.65f,.12f,.55f,.30f,.50f,.55f,.15f};
 static float tone(float hz,float t){return std::sin(tau*hz*t);}
 static float ramp(float v,float target,float k){return v+(target-v)*k;}
public:
 SoundMixer(){age_.fill(-1);}
 // [SOUND_SYNTH] تعديل ترددات النغمات وشدة المؤثرات وأغلفتها الزمنية هنا.
 void render(std::int16_t* out,int count,MixInput in){
  for(unsigned i=0;i<age_.size();i++)if(in.events&(1u<<i))age_[i]=0;
  constexpr float hz[]={28,45,55,66,24};
  for(int i=0;i<count;i++){
   rng_=1664525u*rng_+1013904223u;float raw=float(rng_>>8)/8388608.f-1;noise_=ramp(noise_,raw,.055f);
   frequency_=ramp(frequency_,hz[std::clamp(in.zone,0,4)],.0005f);phase_+=tau*frequency_/sampleRate;if(phase_>tau)phase_-=tau;
   rocketGain_=ramp(rocketGain_,in.rocket?1.f:0.f,.0005f);engineGain_=ramp(engineGain_,std::clamp(std::abs(in.engine)/5,0.f,1.f),.001f);grillGain_=ramp(grillGain_,in.grill?1.f:0.f,.001f);master_=ramp(master_,in.muted?0.f:1.f,.004f);
   float v=.10f*std::sin(phase_)+.035f*std::sin(phase_*2)+.035f*std::sin(phase_*5)+.17f*noise_;
   v+=rocketGain_*(.58f*noise_+.15f*std::sin(phase_)+.10f*std::sin(phase_*3));v+=engineGain_*(.11f*std::sin(phase_*3)+.14f*noise_);v+=grillGain_*.07f*raw;
   for(unsigned k=0;k<age_.size();k++)if(age_[k]>=0){float t=float(age_[k]++)/sampleRate,d=lengths[k];if(t>=d){age_[k]=-1;continue;}float e=std::min(1.f,t/.012f)*(1-t/d);float w=0;
    switch(static_cast<Sound>(k)){
     case Sound::Launch:w=.65f*noise_+.23f*tone(52,t);break;
     case Sound::Return:w=.25f*tone(180,t)+.20f*noise_;break;
     case Sound::Door:w=.30f*noise_+.10f*tone(90,t);break;
     case Sound::Sale:w=.28f*tone(880,t)+.19f*tone(1320,t)+.12f*raw*(t<.08f);break;
     case Sound::Switch:w=.20f*tone(600,t)+.14f*raw;break;
     case Sound::Fridge:w=.23f*noise_+.10f*tone(120,t);break;
     case Sound::Grill:w=.29f*raw;break;
     case Sound::Curtain:w=.20f*raw+.08f*noise_;break;
     case Sound::Ride:w=.25f*tone(330,t)+.12f*tone(495,t);break;
     case Sound::Step:w=.20f*noise_+.09f*tone(75,t);break;
     default:break;
    }v+=e*w;
   }
   out[i]=static_cast<std::int16_t>(32760*std::clamp(v*master_,-1.f,1.f));
  }
 }
};
}
