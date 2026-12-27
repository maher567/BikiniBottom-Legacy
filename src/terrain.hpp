#pragma once
#include <algorithm>
#include <cmath>
namespace bb {
struct Seabed {
 static constexpr float extent=68.f;
 static float smooth(float v){v=std::clamp(v,0.f,1.f);return v*v*(3-2*v);}
 static float height(float x,float z){
  // All existing walkable areas, roads and buildings keep their original level.
  float edge=smooth((std::max(std::abs(x),std::abs(z))-46.f)/8.f);
  float trench=std::exp(-std::pow((x+56.f+2.f*std::sin(z*.10f))/3.7f,2.f));
  return -.06f+edge*(1.5f*std::sin(x*.20f)*std::cos(z*.17f)+.65f*std::cos(z*.42f)-8.5f*trench);
 }
 static bool teapotBlocked(float x,float z){return std::hypot(x+39.f,z+12.f)<4.1f;}
};
}
