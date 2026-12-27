// Original procedural seabed and decorative landmarks using only fixed-function drawing.
namespace {
void seabedVertex(float x,float z){
 float dx=(Seabed::height(x+.2f,z)-Seabed::height(x-.2f,z))/.4f;
 float dz=(Seabed::height(x,z+.2f)-Seabed::height(x,z-.2f))/.4f;
 float h=Seabed::height(x,z),deep=std::clamp(-h/9.f,0.f,1.f);color({1-.38f*deep,1-.25f*deep,1-.10f*deep});glNormal3f(-dx,1,-dz);glTexCoord2f(x/7,z/7);glVertex3f(x,h,z);
}
void footpath(float x0,float z0,float x1,float z1,float bend,float width){
 float dx=x1-x0,dz=z1-z0,len=std::hypot(dx,dz),nx=-dz/len,nz=dx/len;
 color({.77f,.65f,.43f});glBegin(GL_QUAD_STRIP);glNormal3f(0,1,0);
 for(int i=0;i<=32;i++){float t=i/32.f,k=bend*sinf(pi*t),x=x0+dx*t+nx*k,z=z0+dz*t+nz*k;for(float sign:{-1.f,1.f})glVertex3f(x+sign*nx*width/2,.045f,z+sign*nz*width/2);}glEnd();
}
void teapotHouse(){Matrix m;tr(-39,0,-12);ell(0,2.35f,0,2.75f,2.45f,2.4f,{.95f,.55f,.37f});tube(0,.02f,0,2.2f,.30f,2.4f,wood);ell(0,4.6f,0,1.95f,.44f,1.8f,cream);ell(0,5.15f,0,.48f,.45f,.48f,gold);
 {Matrix q;tr(2.45f,2.6f,0);ring(0,0,0,1.35f,.24f,teal);}
 bar({-2.2f,1.65f,0},{-3.1f,2.25f,0},.52f,cream);bar({-3.1f,2.25f,0},{-3.65f,3.45f,0},.42f,cream);ell(-3.65f,3.45f,0,.43f,.16f,.43f,teal);
 box(0,1.18f,2.42f,1.25f,2.36f,.20f,teal);ell(0,2.35f,2.42f,.63f,.34f,.14f,teal);ell(.4f,1.1f,2.56f,.09f,.09f,.09f,gold);porthole(1.1f,3.2f,1.85f,.48f);}
void shellFan(float x,float z,float size,Color c){Matrix m;tr(x,.06f,z);rot(30,1,0,0);sc(size,size,size);color(c);glBegin(GL_TRIANGLE_FAN);glNormal3f(0,0,1);glVertex3f(0,0,0);for(int i=0;i<=24;i++){float a=pi*i/24;float r=1+.08f*cosf(a*12);glVertex3f(r*cosf(a),r*sinf(a),.13f);}glEnd();for(int i=1;i<12;i++){float a=pi*i/12;bar({0,0,.02f},{cosf(a),sinf(a),.15f},.018f,cream);}}
void starfish(float x,float z,float s){Matrix m;tr(x,.07f,z);sc(s,s,s);color({.98f,.45f,.25f});glBegin(GL_TRIANGLE_FAN);glNormal3f(0,1,0);glVertex3f(0,.09f,0);for(int i=0;i<=10;i++){float a=2*pi*i/10,r=i%2?.40f:1.f;glVertex3f(r*cosf(a),0,r*sinf(a));}glEnd();}
void seaGrass(float x,float z,float t,int id){Matrix m;tr(x,0,z);for(int k=0;k<4;k++){float a=k*pi/2+id;Vec p{0,0,0};for(int j=1;j<=5;j++){float h=j*.29f;Vec q{.36f*h*sinf(a+t*.8f+h),h,.3f*h*cosf(a+h)};bar(p,q,.055f+(5-j)*.017f,k%2?leaf:teal);p=q;}}}
void trenchScenery(){
 for(auto a:trenchRocks){float y=Seabed::meshHeight(a.x,a.z);ell(a.x,y+.22f*a.r,a.z,a.r,.78f*a.r,a.r*.88f,{.25f,.43f,.48f});Matrix m;tr(a.x,y+.65f*a.r,a.z);coral(0,0,.65f*a.r,purple);}
 for(float x:{-52.f,-55.f,-58.f,-61.f}){float y=Seabed::meshHeight(x,9.5f);tube(x,y,9.5f,.18f,1.1f,.12f,blue);glPushAttrib(GL_ALL_ATTRIB_BITS);glDisable(GL_LIGHTING);ell(x,y+1.25f,9.5f,.20f,.24f,.20f,{.32f,.95f,.92f});glPopAttrib();}
}
void scenery(const State&s){
 trenchScenery();
 // Decorative gardens are placed outside the main entrance aisles.
 for(int i=0;i<13;i++){float x=-44+(i%3)*2.2f,z=-39+(i/3)*7.f;seaGrass(x,z,s.time,i);shellFan(x+.8f,z+.4f,.55f+(i%3)*.14f,i%2?pink:cream);starfish(x+.9f,z-1,.42f);}
 for(int i=0;i<12;i++){float x=7+i*3.3f,z=43+(i%2);seaGrass(x,z,s.time,i);shellFan(x+.7f,z-.6f,.65f,i%2?purple:gold);starfish(x,z-1.3f,.55f);}
 for(int i=0;i<10;i++){float x=10+i*3.4f,z=-42;seaGrass(x,z,s.time,i);starfish(x+.8f,z+.8f,.48f);}
 // Low colorful bollards at the central plaza; no barriers placed in the main road.
 for(float x:{-6.2f,6.2f})for(float z:{-6.2f,6.2f}){tube(x,0,z,.28f,.85f,.25f,blue);ell(x,.87f,z,.29f,.19f,.29f,gold);}
}
}
