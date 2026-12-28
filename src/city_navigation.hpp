#pragma once
#include "collision.hpp"
namespace bb {
struct AirVolume {float x0,x1,z0,z1,top;};
// Conservative envelopes around landmarks, not a triangle-mesh rigid body solver.
// [AIR_VOLUMES] مستطيلات أفقية وارتفاعات حماية تقريبية للمعالم.
// عند تعديل حجم مبنى يجب تحديث صندوقه هنا أيضا.
inline constexpr AirVolume cityVolumes[]={
 {-36.5f,-25.5f,-33.5f,-22.f,12.f}, // pineapple crown
 {-22.5f,-13.5f,-34.5f,-25.5f,6.f}, // rock and antenna
 {-14.5f,-7.f,-23.5f,-16.5f,7.f}, // shell
 {-43.5f,-34.f,-15.f,-9.f,6.f}, // teapot
 {-32.3f,-15.7f,9.7f,25.9f,9.5f}, // restaurant and flags
 {-36.2f,-10.8f,27.5f,32.2f,4.2f}, // plaza furniture
 {17.5f,32.5f,-28.5f,-23.5f,17.5f}, // wheel and gondolas
 {8.8f,15.2f,-22.2f,-15.8f,6.f}, // carousel
 {31.8f,38.2f,-36.3f,-30.7f,5.f}, // swing
 {35.2f,40.8f,-21.8f,-16.2f,4.f}, // booth
 {8.3f,13.7f,5.6f,10.f,4.f}, // office
 {37.1f,40.9f,10.1f,13.9f,8.7f} // lighthouse
};
// [AIR_COLLISION] يمنع دخول ممر الصاروخ أو اختراق المباني عند التحليق المنخفض.
inline bool cityFlightClear(float x,float z,float y){
 // The rocket corridor is reserved for its full launch trajectory.
 if(diskBox(x,z,2.7f,27.5f,34.5f,-2.5f,.5f))return false;
 const float bottom=y-1.25f;
 for(const auto& v:cityVolumes)if(bottom<v.top&&diskBox(x,z,2.7f,v.x0,v.x1,v.z0,v.z1))return false;
 // Decorative organisms remain non-solid; keep conservative clearance over rim rocks and lamps.
 if(bottom<3.f&&std::hypot(x,z)>46.f)return false;
 return true;
}
}
