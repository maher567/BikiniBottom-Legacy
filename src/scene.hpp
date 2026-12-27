#pragma once
#include "world.hpp"
#include "gl_api.hpp"
namespace bb {
class Scene {GLuint sand_=0,coral_=0;void ground();void homes(const State&);void restaurant(const State&);void park(const State&);void harbor(const State&);void launch(const State&);void ocean(const State&);public:void init();void draw(const State&,int w,int h);};
}
