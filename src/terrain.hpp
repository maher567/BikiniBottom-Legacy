#pragma once
#include <algorithm>
#include <cmath>
namespace bb {
struct TrenchRock {float x,z,r;};
inline constexpr TrenchRock trenchRocks[]={{-53,7.5f,1.1f},{-56,1.8f,.9f},{-59,7.1f,1.4f},{-62,1.5f,1.2f},{-55,-8,1.3f},{-59,-12,1.1f},{-62,12,1.5f}};
struct Seabed {
 static constexpr float extent=68.f;
 static float smooth(float v){v=std::clamp(v,0.f,1.f);return v*v*(3-2*v);}
 // [TERRAIN_HEIGHT] ارتفاع الرمل والخندق من دالة رياضية.
 static float height(float x,float z){
  // All existing walkable areas, roads and buildings keep their original level.
  float edge=smooth((std::max(std::abs(x),std::abs(z))-46.f)/8.f);
  float trench=std::exp(-std::pow((x+56.f+2.f*std::sin(z*.10f))/3.7f,2.f));
  return -.06f+edge*(1.5f*std::sin(x*.20f)*std::cos(z*.17f)+.65f*std::cos(z*.42f)-8.5f*trench);
 }
 // Interpolate exactly on the rendered 2-unit triangle grid.
 // [TERRAIN_SAMPLE] استيفاء ارتفاع اللاعب بين رؤوس مثلثات التضاريس.
 static float meshHeight(float x,float z){
  x=std::clamp(x,-extent,extent);z=std::clamp(z,-extent,extent);
  float x0=std::min(66.f,2*std::floor(x/2)),z0=std::min(66.f,2*std::floor(z/2)),u=(x-x0)/2,v=(z-z0)/2;
  float a=height(x0,z0),b=height(x0+2,z0),c=height(x0+2,z0+2),d=height(x0,z0+2);
  return u>=v?a+(b-a)*u+(c-b)*v:a+(d-a)*v+(c-d)*u;
 }
 static bool trenchBlocked(float x,float z){
  for(auto a:trenchRocks)if(std::hypot(x-a.x,z-a.z)<a.r+.35f)return true;
  for(float a:{-52.f,-55.f,-58.f,-61.f})if(std::hypot(x-a,z-9.5f)<.53f)return true;
  return false;
 }
 static bool teapotBlocked(float x,float z){return std::hypot(x+39.f,z+12.f)<4.1f;}
};
}
