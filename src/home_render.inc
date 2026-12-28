// Included inside namespace bb in scene.cpp; uses its legacy geometry primitives.
namespace {
void pineappleBand(float a,float b,float y0,float y1,Color c,float r=HomeLayout::radius){
 color(c);glBegin(GL_QUADS);glNormal3f(sinf((a+b)/2),0,cosf((a+b)/2));
 glVertex3f(r*sinf(a),y0,r*cosf(a));glVertex3f(r*sinf(b),y0,r*cosf(b));glVertex3f(r*sinf(b),y1,r*cosf(b));glVertex3f(r*sinf(a),y1,r*cosf(a));glEnd();
}
// [HOME_DOOR] موضع الباب وأبعاده؛ s.homeDoor نسبة الفتح من صفر إلى واحد.
void homeDoorGeometry(const State& s){
 const Color metal{.19f,.43f,.58f};
 // Door frame and two sliding leaves retract into the shell.
 for(float x:{-1.42f,1.42f})box(x,1.65f,4.53f,.22f,3.25f,.28f,metal);
 box(0,3.24f,4.52f,3.05f,.22f,.28f,metal);
 for(int sign:{-1,1}){float x=sign*(.68f+1.36f*s.homeDoor);box(x,1.65f,4.47f,1.36f,3.0f,.16f,blue);box(x,2.55f,4.56f,.86f,.56f,.05f,teal);ell(x-sign*.45f,1.5f,4.60f,.10f,.10f,.08f,gold);}
}
// [HOME_INTERIOR] ترتيب الأثاث والتلفاز والمطبخ والمصباح.
void homeFurniture(const State& s){
 const Color metal{.19f,.43f,.58f};
 // Living room: couch, rug, television console and animated screen.
 box(-2.52f,.47f,1.15f,1.65f,.62f,2.2f,pink);box(-3.24f,1.06f,1.15f,.22f,1.1f,2.2f,pink);
 for(float zz:{.17f,2.13f})box(-2.52f,.82f,zz,1.65f,.38f,.22f,purple);
 for(float zz:{.63f,1.64f})box(-2.53f,.85f,zz,1.2f,.18f,.84f,cream);
 box(2.45f,.59f,1.6f,1.5f,.85f,1.1f,wood);box(2.45f,1.45f,1.6f,.25f,1.05f,1.2f,road);box(2.29f,1.45f,1.6f,.055f,.78f,.95f,s.homeTV?teal:road);
 box(0,.17f,1.3f,2.4f,.025f,2.0f,purple);
 // Bedroom and kitchenette: independently modeled furnishings with shared collision footprints.
 box(2.4f,.45f,-1.425f,1.7f,.6f,2.55f,wood);box(2.4f,.83f,-1.425f,1.6f,.22f,2.4f,teal);box(2.4f,1.03f,-2.34f,1.25f,.18f,.48f,cream);box(2.4f,.91f,-.88f,1.62f,.12f,1.3f,pink);
 box(-1.95f,.69f,-2.225f,2.4f,1.05f,1.15f,wood);box(-1.95f,1.24f,-2.225f,2.48f,.14f,1.19f,cream);ell(-2.4f,1.34f,-2.25f,.42f,.12f,.35f,metal);bar({-2.4f,1.3f,-2.65f},{-2.4f,1.76f,-2.65f},.055f,metal);bar({-2.4f,1.76f,-2.65f},{-2.4f,1.76f,-2.38f},.055f,metal);
 tube(0,.17f,-.4f,.15f,.8f,.15f,wood);tube(0,.97f,-.4f,.65f,.13f,.65f,cream);tube(.18f,1.10f,-.45f,.13f,.28f,.14f,pink);
 // A point light is enabled while the player occupies the home; lamp visual also tracks switch.
 tube(0,4.82f,0,.05f,.42f,.05f,metal);ell(0,4.54f,0,.46f,.22f,.46f,s.homeLamp?cream:metal);
}
void homeShell();
}
#include "mirror_render.inc"
namespace {
// [HOME_SHAPE] جدار الأناناس وفتحات النوافذ والسقف والأوراق.
void homeShell(){
 const float r=HomeLayout::radius;constexpr int N=64;const Color amber{.78f,.36f,.09f}, wall{.99f,.65f,.19f}, pale{1,.82f,.42f}, metal{.19f,.43f,.58f};
 // Floor, doorway threshold, and curved shell with real openings (not a solid sphere).
 tube(0,0,0,r,.16f,r,cream);box(0,.08f,5.15f,2.8f,.16f,1.2f,wood);
 for(int i=0;i<N;i++){
  float a=2*pi*i/N,b=2*pi*(i+1)/N;bool door=i<3||i>=61,win=(i>=7&&i<11)||(i>=53&&i<57);
  if(door){pineappleBand(a,b,3.15f,5,wall);continue;}
  if(win){pineappleBand(a,b,.16f,2.1f,wall);pineappleBand(a,b,3.5f,5,wall);continue;}
  for(int j=0;j<4;j++)pineappleBand(a,b,.16f+1.21f*j,.16f+1.21f*(j+1),(i+j)%2?pale:wall);
  if(i%2==0){float mid=(a+b)/2;for(int j=0;j<4;j++){float y=.16f+1.21f*j;bar({(r+.018f)*sinf(a),y,(r+.018f)*cosf(a)},{(r+.018f)*sinf(b),y+1.21f,(r+.018f)*cosf(b)},.022f,amber);bar({(r+.018f)*sinf(b),y,(r+.018f)*cosf(b)},{(r+.018f)*sinf(a),y+1.21f,(r+.018f)*cosf(a)},.022f,amber);ell((r+.035f)*sinf(mid),y+.60f,(r+.035f)*cosf(mid),.055f,.07f,.055f,amber);}}
 }
 // Curved pineapple crown: upper half of an ellipsoid with eight leaf clusters.
 for(int j=0;j<12;j++){float p=pi*j/24,q=pi*(j+1)/24;color(j%2?gold:wall);glBegin(GL_QUAD_STRIP);for(int i=0;i<=N;i++){float a=2*pi*i/N;for(float t:{p,q}){glNormal3f(cosf(t)*sinf(a),sinf(t),cosf(t)*cosf(a));glVertex3f(r*cosf(t)*sinf(a),5+3.4f*sinf(t),r*cosf(t)*cosf(a));}}glEnd();}
 for(int i=0;i<9;i++){Matrix q;rot(i*40.f,0,1,0);tr(0,8.1f,0);rot(28.f,0,0,1);ell(0,1.65f,0,.48f,2.05f,.32f,leaf);}
}
void pineappleHome(const State& s){
 Matrix m;tr(HomeLayout::x,0,HomeLayout::z);
 const float r=HomeLayout::radius;constexpr int N=64;const Color metal{.19f,.43f,.58f};
 homeShell();homeDoorGeometry(s);
 homeFurniture(s);homeMirror(s);
 // Windows: frame along each curved opening, then translucent panels.
 for(int k:{7,53}){float a=2*pi*k/N,b=2*pi*(k+4)/N;for(float y:{2.1f,3.5f})bar({r*sinf(a),y,r*cosf(a)},{r*sinf(b),y,r*cosf(b)},.10f,metal);for(float t:{a,b})bar({r*sinf(t),2.1f,r*cosf(t)},{r*sinf(t),3.5f,r*cosf(t)},.10f,metal);glassQuad({Vec{r*sinf(a),2.1f,r*cosf(a)},Vec{r*sinf(b),2.1f,r*cosf(b)},Vec{r*sinf(b),3.5f,r*cosf(b)},Vec{r*sinf(a),3.5f,r*cosf(a)}},{.28f,.84f,.92f},.32f);}
}
}
