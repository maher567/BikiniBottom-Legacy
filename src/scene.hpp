#pragma once
#include "world.hpp"
#include "gl_api.hpp"
namespace bb {
class Scene {GLuint sand_=0,staticGround_=0,staticReefs_=0;void ground();void reefs();void homes(const State&);void restaurant(const State&);void park(const State&);void harbor(const State&);void launch(const State&);void ocean(const State&);public:void init(bool cache=true);void draw(const State&,int w,int h);};
}
