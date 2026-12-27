#pragma once
#include <algorithm>
#include <cmath>
namespace bb {
// Bounded, continuous approximation of moving light on the seabed.
inline float causticAlpha(float x,float z,float t){
 const float a=std::sin(.86f*x+.37f*z+.7f*t+1.3f*std::sin(.28f*z-.4f*t));
 const float b=std::sin(.32f*x-.92f*z-.5f*t+1.1f*std::sin(.21f*x+.3f*t));
 const float ridge=std::max(0.f,1.f-3.f*std::min(std::abs(a),std::abs(b)));
 return .22f*ridge*ridge;
}
inline bool causticSand(float x,float z){return std::abs(x)>5.5f&&std::abs(z)>5.5f&&std::abs(x)<44&&std::abs(z)<44;}
inline float contactAlpha(float radius){const float k=1-std::clamp(radius,0.f,1.f);return .34f*k*k;}
}
