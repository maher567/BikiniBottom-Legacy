#include "audio.hpp"
#include "audio_events.hpp"
#include <atomic>
#include <chrono>
#include <cstdio>
#include <thread>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>
#endif
namespace bb {
// [AUDIO_ENGINE] خيط مستقل لمزج العينات وإرسالها إلى جهاز Windows.
struct AmbientAudio::Impl {
 ZoneSelector selector;SoundEvents events;std::atomic<int> zone{0},state{0},blocks{0};std::atomic<unsigned> pending{soundBit(Sound::Ride)},failure{0};std::atomic<bool> muted{false},rocket{false},grill{false},quit{false};std::atomic<float> engine{0};std::thread worker;
 ~Impl(){quit=true;if(worker.joinable())worker.join();}
 void start(){
#ifdef _WIN32
  if(!worker.joinable()){state=0;failure=0;worker=std::thread([this]{run();});}
#endif
 }
#ifdef _WIN32
 // [AUDIO_OUTPUT] فتح WaveOut وتجديد الحزم المكتملة حتى إنهاء التطبيق.
 void run(){
  WAVEFORMATEX format{};format.wFormatTag=WAVE_FORMAT_PCM;format.nChannels=2;format.nSamplesPerSec=sampleRate*2;format.wBitsPerSample=16;format.nBlockAlign=4;format.nAvgBytesPerSec=sampleRate*8;
  HWAVEOUT device=nullptr;MMRESULT err=waveOutOpen(&device,WAVE_MAPPER,&format,0,0,CALLBACK_NULL);if(err!=MMSYSERR_NOERROR){failure=err;state=-1;return;}
  constexpr int size=1024;std::array<std::array<std::int16_t,size*4>,3> samples{};std::array<std::int16_t,size> mono{};std::array<WAVEHDR,3> headers{};SoundMixer mixer;int prepared=0;
  auto fill=[&](int i){MixInput in;in.zone=zone.load();in.muted=muted.load();in.rocket=rocket.load();in.grill=grill.load();in.engine=engine.load();in.events=pending.exchange(0);mixer.render(mono.data(),size,in);for(int j=0;j<size;j++)for(int k=0;k<4;k++)samples[i][4*j+k]=mono[j];return waveOutWrite(device,&headers[i],sizeof(WAVEHDR));};
  for(int i=0;i<3;i++){headers[i].lpData=reinterpret_cast<LPSTR>(samples[i].data());headers[i].dwBufferLength=size*8;err=waveOutPrepareHeader(device,&headers[i],sizeof(WAVEHDR));if(err!=MMSYSERR_NOERROR)break;++prepared;err=fill(i);if(err!=MMSYSERR_NOERROR)break;}
  if(err==MMSYSERR_NOERROR){state=1;while(!quit&&err==MMSYSERR_NOERROR){for(int i=0;i<prepared;i++)if(headers[i].dwFlags&WHDR_DONE){++blocks;err=fill(i);if(err!=MMSYSERR_NOERROR)break;}std::this_thread::sleep_for(std::chrono::milliseconds(4));}}
  waveOutReset(device);for(int i=0;i<prepared;i++)waveOutUnprepareHeader(device,&headers[i],sizeof(WAVEHDR));waveOutClose(device);if(err!=MMSYSERR_NOERROR){failure=err;state=-1;}else state=0;
 }
#endif
};
AmbientAudio::AmbientAudio():impl_(new Impl){}
AmbientAudio::~AmbientAudio()=default;
void AmbientAudio::toggle(){auto& a=*impl_;a.muted=!a.muted.load();if(!a.muted&&a.state<0){if(a.worker.joinable())a.worker.join();a.pending.fetch_or(soundBit(Sound::Ride));a.start();}}
// [AUDIO_UPDATE] ربط موضع اللاعب وحالة الصاروخ والمحرك والشواية بالصوت.
void AmbientAudio::update(const State& s,float dt){auto& a=*impl_;a.zone=static_cast<int>(a.selector.update(audioZone(s.player.x,s.player.z,s.camera),dt));a.rocket=s.launched;a.grill=s.grillOn&&s.camera==1&&RestaurantLayout::inside(s.player.x,s.player.z);a.engine=s.camera==3?s.sub.speed:0;a.pending.fetch_or(a.events.observe(s));a.start();}
const char* AmbientAudio::status()const{
#ifdef _WIN32
 if(impl_->state<0)return "ERROR";if(impl_->muted)return "MUTED";return impl_->state==1?"ON":"STARTING";
#else
 return "OFF (no device backend)";
#endif
}
unsigned AmbientAudio::error()const{return impl_->failure.load();}
int AmbientAudio::completed()const{return impl_->blocks.load();}
int audioDiagnostic(){
#ifdef _WIN32
 AmbientAudio audio;State s;for(int i=0;i<100;i++){if(i==10)s.launched=true;if(i==55){s.launched=false;++s.sales;}audio.update(s,.05f);std::this_thread::sleep_for(std::chrono::milliseconds(50));if(audio.error())break;}
 std::printf("Audio: %s | completed buffers: %d | WinMM error: %u\n",audio.status(),audio.completed(),audio.error());return audio.error()||audio.completed()<20?1:0;
#else
 std::puts("Audio device diagnostic requires Windows; offline synthesis is tested separately.");return 1;
#endif
}
}
