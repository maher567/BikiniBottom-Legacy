// Educational procedural park. Uses only the shared fixed-function primitives.
namespace {
void parkBench(float x,float z){box(x,.75f,z,2.6f,.18f,.75f,wood);box(x,1.25f,z-.32f,2.6f,.75f,.14f,wood);for(float dx:{-1.f,1.f})box(x+dx,.35f,z,.17f,.7f,.65f,blue);}
void parkFlower(float x,float z,float t,int k){Matrix m;tr(x,0,z);float sway=.32f*sinf(t*1.5f+k);bar({0,0,0},{sway,1.7f,0},.09f,leaf);for(int i=0;i<6;i++){float a=i*pi/3;ell(sway+.42f*cosf(a),1.7f+.42f*sinf(a),0,.26f,.26f,.18f,k%2?pink:purple);}ell(sway,1.7f,.17f,.23f,.23f,.11f,gold);}
void parkJelly(float x,float y,float z,float t,int k){Matrix m;tr(x,y,z);sc(1+.1f*sinf(t*2+k),1,1+.1f*sinf(t*2+k));ell(0,0,0,.6f,.4f,.6f,k%2?pink:purple);for(int j=0;j<6;j++){float a=j*pi/3;Vec p{.34f*cosf(a),-.2f,.34f*sinf(a)};for(int n=1;n<=5;n++){Vec q{.34f*cosf(a)+.15f*sinf(t*2+n*.8f+j),-.2f-n*.23f,.34f*sinf(a)};bar(p,q,.04f,k%2?purple:pink);p=q;}}}
}
void Scene::park(const State&s){
 box(24,.14f,-26,31,.24f,27,{.64f,.78f,.43f});
 // Plank path links the entrance, gardens, rides and ticket office.
 for(int i=0;i<25;i++)box(9+i*1.2f,.29f,-12,1.15f,.12f,2.6f,wood);
 for(int i=0;i<17;i++)box(19,.29f,-13-i*1.25f,2.4f,.12f,1.2f,wood);
 for(int i=0;i<12;i++)box(20+i*1.2f,.29f,-38,1.15f,.12f,2.6f,wood);
 for(float x:{9.f,15.f,22.f,29.f,36.f})lamp(x,-10);
 // Gardens and a coral arch at the west entrance.
 for(int i=0;i<13;i++){float x=10+(i%7)*4.6f,z=i<7?-39:-15.5f;coral(x,z,.7f+(i%3)*.25f,i%3==0?pink:i%3==1?teal:purple);parkFlower(x+.7f,z+.6f,s.time,i);}
 for(int i=0;i<16;i++){float a=i*pi/16,b=(i+1)*pi/16;bar({7+2.3f*cosf(a),2.3f*sinf(a)+.7f,-12},{7+2.3f*cosf(b),2.3f*sinf(b)+.7f,-12},.35f,pink);}for(float x:{4.7f,9.3f})tube(x,0,-12,.42f,.8f,.34f,pink);
 for(int i=0;i<7;i++){float a=i*2.4f;parkJelly(13+i*3.3f,6+.8f*sinf(s.time+i),-34+1.7f*sinf(a+s.time*.4f),s.time,i);}
 parkBench(12,-9);parkBench(29,-9);
 // [WHEEL] سرعة دوران العجلة 0.45 راديان/ث وفق ridePhase.
 // Ferris wheel: phase is integrated by State so stopping never resets the angle.
 {Matrix m;tr(25,9,-26);for(float zz:{-.65f,.65f}){ring(0,0,zz,7,.23f,purple);bar({-4,-8.7f,zz},{0,0,zz},.34f,blue);bar({4,-8.7f,zz},{0,0,zz},.34f,blue);}bar({0,0,-1.1f},{0,0,1.1f},.35f,steel);
 for(int i=0;i<8;i++){float t=s.ridePhase*.45f+i*pi/4;Vec p{7*cosf(t),7*sinf(t),0};for(float zz:{-.65f,.65f})bar({0,0,zz},{p.x,p.y,zz},.12f,cream);bar({p.x,p.y,-.9f},{p.x,p.y,.9f},.10f,wood);bar({p.x,p.y,0},{p.x,p.y-.6f,0},.08f,wood);box(p.x,p.y-.85f,0,1.45f,.22f,1.25f,i%2?gold:pink);box(p.x,p.y-.42f,-.5f,1.45f,.75f,.18f,teal);for(float dx:{-.64f,.64f})box(p.x+dx,p.y-.48f,0,.17f,.65f,1.25f,i%2?gold:pink);}}
 // [CAROUSEL] دوران الدوارة حول محور Y وسرعة 28 درجة/ث.
 // Carousel with fish-shaped seats and striped canopy.
 {Matrix m;tr(12,0,-19);tube(0,.1f,0,3,.5f,3,blue);tube(0,.5f,0,.25f,4,.25f,wood);rot(s.ridePhase*28,0,1,0);for(int i=0;i<12;i++){float a=i*pi/6,b=(i+1)*pi/6;color(i%2?pink:cream);glBegin(GL_TRIANGLES);glNormal3f(0,1,0);glVertex3f(0,5.8f,0);glVertex3f(3*cosf(a),4.5f,3*sinf(a));glVertex3f(3*cosf(b),4.5f,3*sinf(b));glEnd();}for(int i=0;i<6;i++){float t=i*pi/3,x=2*cosf(t),z=2*sinf(t);bar({x,.7f,z},{x,4.5f,z},.07f,cream);fish(x,1.25f+.25f*sinf(s.ridePhase*2+i),z,-t*180/pi,i%2?teal:gold);}}
 // [SWING] زاوية الأرجوحة جيبية بسعة 25 درجة.
 // Swing: fixed A-frame with a moving seat, visually separate from walkways.
 for(float x:{32.4f,37.6f}){bar({x,.2f,-35.8f},{x,4.5f,-33.5f},.16f,blue);bar({x,.2f,-31.2f},{x,4.5f,-33.5f},.16f,blue);}bar({32.4f,4.5f,-33.5f},{37.6f,4.5f,-33.5f},.22f,gold);
 {Matrix m;tr(35,4.5f,-33.5f);rot(25*sinf(s.ridePhase*1.6f),1,0,0);for(float x:{-.8f,.8f})bar({x,0,0},{x,-3.1f,0},.045f,wood);box(0,-3.1f,0,1.9f,.18f,.85f,pink);}
 // [BOOTH] الكشك وأبوابه ومكتب التحكم ومصباحه.
 // Ticket/control booth: real shell, openable sliding entrance, furnished interior.
 box(38,.2f,-19,5,.4f,5,cream);box(35.625f,1.65f,-19,.25f,3.3f,5,teal);box(40.375f,1.65f,-19,.25f,3.3f,5,teal);box(38,1.65f,-21.375f,5,3.3f,.25f,teal);box(38,3.4f,-19,5.4f,.35f,5.4f,gold);
 for(float x:{36.3f,39.7f}){box(x,.65f,-16.625f,1.6f,1.3f,.25f,teal);box(x,2.9f,-16.625f,1.6f,.8f,.25f,teal);}
 box(38,3.02f,-16.625f,1.8f,.56f,.25f,blue);box(38,.13f,-15.95f,2,.24f,1,wood);
 for(int sign:{-1,1}){float x=38+sign*(.45f+.9f*s.parkDoor);box(x,1.38f,-16.65f,.9f,2.6f,.17f,blue);ell(x-sign*.22f,1.3f,-16.53f,.08f,.08f,.08f,gold);}
 box(37.9f,.9f,-20.5f,3.8f,1.2f,1,wood);box(37.9f,1.56f,-20.5f,3.8f,.14f,1.05f,cream);box(38,1.98f,-20.5f,1.35f,.72f,.25f,blue);box(38,1.98f,-20.34f,1.1f,.48f,.05f,s.ride?leaf:red);for(int i=0;i<4;i++)ell(36.6f+i*.35f,1.68f,-20.15f,.11f,.065f,.11f,i%2?gold:red);
 // Decorative fascia and roof trim stay within the booth footprint.
 box(38,3.39f,-16.4f,5.25f,.17f,.18f,blue);for(float x:{35.75f,40.25f})box(x,3.39f,-19,.16f,.17f,5.1f,blue);
 ell(38,3.03f,-19,.30f,.14f,.30f,s.parkLamp?cream:road);
 for(float x:{36.3f,39.7f})pane(x,1.9f,-16.48f,1.45f,1.2f);
}
