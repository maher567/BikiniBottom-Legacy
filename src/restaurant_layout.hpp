#pragma once
#include <cmath>
#include "collision.hpp"
namespace bb {
struct RestaurantLayout {
 static constexpr float cx=-24, front=25;
 static bool inside(float x,float z){return x>-31.5f&&x<-16.5f&&z>10.5f&&z<24.5f;}
 static bool nearDoor(float x,float z){return std::hypot(x-cx,z-front)<4.f;}
 static bool inDoor(float x,float z){return x>-26&&x<-22&&z>24.1f&&z<25.6f;}
 static bool nearGrill(float x,float z){return std::hypot(x+29,z-12)<2.8f;}
 static bool nearFridge(float x,float z){return std::hypot(x+19,z-11.5f)<3.5f;}
 static bool nearCash(float x,float z){return std::hypot(x+24,z-15)<2.7f;}
 static bool furniture(float x,float z){
  constexpr float r=.35f;
  constexpr float bounds[][4]={{-30.1f,-25.9f,17.9f,22.1f},{-22.1f,-17.9f,17.9f,22.1f},{-31.5f,-21.5f,14.3f,15.5f},{-30.5f,-27.5f,10.6f,12.1f},{-20.1f,-17.9f,10.6f,12.3f},{-26.8f,-23.2f,10.6f,11.9f},{-31.3f,-30.1f,11.9f,14.f},{-20.1f,-17.9f,12.3f,13.1f},{-36.1f,-31.9f,27.9f,32.1f},{-15.1f,-10.9f,27.9f,32.1f}};
  for(auto &b:bounds)if(diskBox(x,z,r,b[0],b[1],b[2],b[3]))return true;
  return false;
 }
};
}
