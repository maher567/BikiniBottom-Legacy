#include "scene.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
using namespace bb;
namespace { Scene scene;State state;bool keys[256]{};int width=1280,height=800,lastX=0,lastY=0;bool drag=false;auto previous=std::chrono::steady_clock::now();
void display(){scene.draw(state,width,height);glutSwapBuffers();}
void reshape(int w,int h){width=w;height=h;}
void key(unsigned char k,int,int){keys[k]=true;switch(k){case '1':state.camera=1;break;case '2':state.camera=2;break;case '3':state.camera=3;break;case 'e':if(state.camera!=1)break;if(HomeLayout::nearDoor(state.player.x,state.player.z))state.homeOpen=!state.homeOpen;else if(std::hypot(state.player.x+24,state.player.z-25)<5)state.doorOpen=!state.doorOpen;break;case 'f':if(state.camera==1&&HomeLayout::inside(state.player.x,state.player.z))state.homeLamp=!state.homeLamp;break;case 't':if(state.camera==1&&HomeLayout::inside(state.player.x,state.player.z))state.homeTV=!state.homeTV;break;case 'r':state.launched=true;state.rocketTime=0;break;case 'l':state.lights=!state.lights;break;case 'p':state.ride=!state.ride;break;case 27:glutLeaveMainLoop();break;}}
void keyup(unsigned char k,int,int){keys[k]=false;}
void mouse(int b,int a,int x,int y){if(b==GLUT_LEFT_BUTTON){drag=a==GLUT_DOWN;lastX=x;lastY=y;}}
void motion(int x,int y){if(!drag)return;float dx=(x-lastX)*.005f,dy=(y-lastY)*.005f;lastX=x;lastY=y;if(state.camera==2)state.orbit-=dx;else if(state.camera==1){state.yaw+=dx;state.pitch=std::clamp(state.pitch-dy,-1.3f,1.3f);}}
void tick(int){auto now=std::chrono::steady_clock::now();float dt=std::min(.05f,std::chrono::duration<float>(now-previous).count());previous=now;state.update(dt);if(state.camera==1){Vec f=forward(state.yaw),right{cosf(state.yaw),0,sinf(state.yaw)};Vec v{};if(keys['w'])v=v+f;if(keys['s'])v=v-f;if(keys['d'])v=v+right;if(keys['a'])v=v-right;float len=std::hypot(v.x,v.z);if(len>0)v=v*(6*dt/len);Vec p=state.player;p.x+=v.x;if(!blocked(p,state.door>.9f,state.homeDoor>.9f))state.player=p;p=state.player;p.z+=v.z;if(!blocked(p,state.door>.9f,state.homeDoor>.9f))state.player=p;}else if(state.camera==2){if(keys['a'])state.orbit-=dt;if(keys['d'])state.orbit+=dt;}glutPostRedisplay();glutTimerFunc(16,tick,0);}
}
int main(int argc,char**argv){glutInit(&argc,argv);glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB|GLUT_DEPTH);glutInitContextVersion(2,1);glutInitWindowSize(width,height);glutCreateWindow("Bikini Bottom - Legacy OpenGL | 1 Walk 2 Orbit 3 Driver  R Rocket  E Door");glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE,GLUT_ACTION_GLUTMAINLOOP_RETURNS);scene.init();glutDisplayFunc(display);glutReshapeFunc(reshape);glutKeyboardFunc(key);glutKeyboardUpFunc(keyup);glutMouseFunc(mouse);glutMotionFunc(motion);glutIgnoreKeyRepeat(1);glutTimerFunc(16,tick,0);std::puts("1 Walk, 2 Orbit, 3 Driver view; WASD; drag LMB; E door near restaurant or pineapple; F home light; T TV; R rocket; L light; P rides; Esc exit.");glutMainLoop();}
