#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
#include <memory>
namespace bb {
enum class AudioZone { Ocean, Homes, Restaurant, Park, Harbor };
inline AudioZone audioZone(float x,float z,int camera){
 if(camera==3)return AudioZone::Harbor;
 if(camera!=1)return AudioZone::Ocean;
 if(x< -7&&z< -7)return AudioZone::Homes;
 if(x< -7&&z>7)return AudioZone::Restaurant;
 if(x>7&&z< -7)return AudioZone::Park;
 if(x>7&&z>7)return AudioZone::Harbor;
 return AudioZone::Ocean;
}
class ZoneSelector {
 AudioZone active_=AudioZone::Ocean,pending_=AudioZone::Ocean;float elapsed_=0;
public:
 AudioZone update(AudioZone next,float dt){if(next!=pending_){pending_=next;elapsed_=0;}else elapsed_+=std::clamp(dt,0.f,.1f);if(elapsed_>=.5f)active_=pending_;return active_;}
};
// Four-second periodic original ambient tones, no external recordings.
inline std::vector<unsigned char> ambientWave(AudioZone zone){
 constexpr int rate=22050,n=rate*4;constexpr double tau=6.283185307179586;
 std::vector<unsigned char> out;out.reserve(44+n*2);
 auto tag=[&](const char* p){for(int i=0;i<4;i++)out.push_back(p[i]);};
 auto le=[&](std::uint32_t v,int bytes){for(int i=0;i<bytes;i++)out.push_back(static_cast<unsigned char>((v>>(8*i))&255));};
 tag("RIFF");le(36+n*2,4);tag("WAVE");tag("fmt ");le(16,4);le(1,2);le(1,2);le(rate,4);le(rate*2,4);le(2,2);le(16,2);tag("data");le(n*2,4);
 const int harmonic[]={112,180,220,264,96};int h=harmonic[static_cast<int>(zone)];
 for(int i=0;i<n;i++){double t=tau*i/n;double v=.04*std::sin(h*t)+.018*std::sin((h+3)*t)*(.5+.5*std::sin(3*t))+.012*std::sin(2*h*t)*(.5+.5*std::cos(5*t));auto sample=static_cast<std::int16_t>(v*32767);le(static_cast<std::uint16_t>(sample),2);}
 return out;
}
struct State;
class AmbientAudio {
 struct Impl;std::unique_ptr<Impl> impl_;
public:
 AmbientAudio();~AmbientAudio();AmbientAudio(const AmbientAudio&)=delete;AmbientAudio& operator=(const AmbientAudio&)=delete;
 void toggle();void update(const State&,float dt);
 const char* status()const;unsigned error()const;int completed()const;
};
int audioDiagnostic();
}
