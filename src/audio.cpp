#include "audio.hpp"
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>
#endif
namespace bb {
void AmbientAudio::stop(){
#ifdef _WIN32
 if(running_)PlaySoundA(nullptr,nullptr,0);
#endif
 running_=false;
}
AmbientAudio::~AmbientAudio(){stop();}
void AmbientAudio::toggle(){enabled_=!enabled_;if(!enabled_)stop();}
void AmbientAudio::update(float x,float z,int camera,float dt){
 auto zone=selector_.update(audioZone(x,z,camera),dt);
#ifdef _WIN32
 if(!enabled_||(running_&&zone==playing_))return;
 stop();buffer_=ambientWave(zone);playing_=zone;
 running_=PlaySoundA(reinterpret_cast<LPCSTR>(buffer_.data()),nullptr,SND_MEMORY|SND_ASYNC|SND_LOOP|SND_NODEFAULT)!=FALSE;
 if(!running_)enabled_=false;
#else
 (void)zone; // Silent backend on non-Windows; synthesis remains testable.
#endif
}
}
