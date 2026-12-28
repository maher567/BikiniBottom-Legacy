#include "scene.hpp"
#include "audio.hpp"
#include "controls.hpp"
#include "control_checks.hpp"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace bb;
namespace {
Scene scene;State state;AmbientAudio audio;Controls controls;
int width=1280,height=800,lastX=0,lastY=0;bool drag=false;float titleTime=0;
auto previous=std::chrono::steady_clock::now();
// [DISPLAY] رسم إطار واحد ثم تبديل مخزني العرض.
void display(){scene.draw(state,width,height);glutSwapBuffers();}
void reshape(int w,int h){width=w;height=h;}
// [KEYBOARD] توجيه ضغطات المفاتيح إلى Controls، والصوت والخروج هنا.
void input(unsigned char k,bool down){auto cmd=controls.set(state,k,down);if(cmd==Command::Audio)audio.toggle();if(cmd==Command::Quit)glutLeaveMainLoop();}
void key(unsigned char k,int,int){if(k<128)input(k,true); }
void keyup(unsigned char k,int,int){if(k<128)input(k,false); }
unsigned char specialCode(int k){switch(k){case GLUT_KEY_UP:return Controls::Up;case GLUT_KEY_DOWN:return Controls::Down;case GLUT_KEY_LEFT:return Controls::Left;case GLUT_KEY_RIGHT:return Controls::Right;default:return 0;}}
void special(int k,int,int){if(auto c=specialCode(k))input(c,true);}
void specialup(int k,int,int){if(auto c=specialCode(k))input(c,false);}
void visibility(int visible){if(visible!=GLUT_VISIBLE){controls.clear();drag=false;}}
#ifdef _WIN32
void pollWindows(){
 // Native virtual keys supplement character callbacks for non-Latin keyboard layouts.
 // Never process keyboard state while another application owns the foreground.
 DWORD pid=0;GetWindowThreadProcessId(GetForegroundWindow(),&pid);
 if(pid!=GetCurrentProcessId()){controls.clear();drag=false;return;}
 for(unsigned char k: {'w','a','s','d','q','z','e','f','t','g','h','c','v','b','m','r','l','p','u','j','k'})input(k,(GetAsyncKeyState(k-'a'+'A')&0x8000)!=0);
 input(Controls::Up,(GetAsyncKeyState(VK_UP)&0x8000)!=0);input(Controls::Down,(GetAsyncKeyState(VK_DOWN)&0x8000)!=0);
 input(Controls::Left,(GetAsyncKeyState(VK_LEFT)&0x8000)!=0);input(Controls::Right,(GetAsyncKeyState(VK_RIGHT)&0x8000)!=0);
}
#endif
void mouse(int b,int a,int x,int y){if(b==GLUT_LEFT_BUTTON){drag=a==GLUT_DOWN;lastX=x;lastY=y;}}
void motion(int x,int y){if(!drag)return;float dx=(x-lastX)*.005f,dy=(y-lastY)*.005f;lastX=x;lastY=y;controls.look(state,dx,dy);}
// [TIMER] قياس زمن الإطار وتحديث الحركة والصوت وعنوان النافذة.
void tick(int){auto now=std::chrono::steady_clock::now();float dt=std::clamp(std::chrono::duration<float>(now-previous).count(),0.f,.25f);previous=now;
#ifdef _WIN32
 pollWindows();
#endif
 controls.advance(state,dt);audio.update(state,dt);
 titleTime+=dt;if(titleTime>=.2f){titleTime=0;char title[320];if(state.camera==3)std::snprintf(title,sizeof title,"Bikini Bottom | DRIVER x %.1f z %.1f altitude %.1f speed %.1f | %s",state.sub.x,state.sub.z,state.sub.y,state.sub.speed,controls.hint);else if(state.camera==2&&state.launchView)std::snprintf(title,sizeof title,"Bikini Bottom | ROCKET %s t %.1f altitude %.1f | %s",state.launched?"FLIGHT":"READY",state.rocketTime,rocket(state.rocketTime).y,controls.hint);else std::snprintf(title,sizeof title,"Bikini Bottom | Mode %d x %.1f z %.1f | %s",state.camera,state.player.x,state.player.z,controls.hint);std::size_t used=std::strlen(title);std::snprintf(title+used,sizeof title-used," | AUDIO %s (%u)",audio.status(),audio.error());glutSetWindowTitle(title);}
 glutPostRedisplay();glutTimerFunc(16,tick,0);}
}
// [STARTUP] خيارات الاختبار، تهيئة نافذة FreeGLUT وربط دوال الأحداث.
int main(int argc,char**argv){
 if(argc>1&&std::strcmp(argv[1],"--audio-test")==0)return audioDiagnostic();
 if(argc>1&&std::strcmp(argv[1],"--check-controls")==0)return runControlChecks(std::cout);
 bool smoke=argc>1&&std::strcmp(argv[1],"--smoke")==0;if(smoke)argc=1;
 glutInit(&argc,argv);glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB|GLUT_DEPTH|GLUT_STENCIL);glutInitContextVersion(2,1);glutInitWindowSize(width,height);
 glutCreateWindow("Bikini Bottom | 1 Walk 2 Orbit 3 Drive | 4 Restaurant 5 Home 6 Park 7 Harbor 8 Reset sub | 9 Rocket | 0 Trench");
 glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE,GLUT_ACTION_GLUTMAINLOOP_RETURNS);scene.init();
 if(smoke){for(int mode=1;mode<=3;mode++){state.camera=mode;scene.draw(state,width,height);glFinish();if(glGetError()!=GL_NO_ERROR){std::fprintf(stderr,"OpenGL smoke failed in camera %d\n",mode);return 1;}std::printf("Camera %d: OK\n",mode);}return 0;}
 glutDisplayFunc(display);glutReshapeFunc(reshape);glutKeyboardFunc(key);glutKeyboardUpFunc(keyup);glutSpecialFunc(special);glutSpecialUpFunc(specialup);glutVisibilityFunc(visibility);glutMouseFunc(mouse);glutMotionFunc(motion);glutIgnoreKeyRepeat(1);
 previous=std::chrono::steady_clock::now();glutTimerFunc(16,tick,0);
 std::puts("1 Walk, 2 Orbit, 3 Driver, 4 Restaurant, 5 Pineapple, 6 Park booth, 7 Harbor office, 8 Reset sub. WASD or arrows; Q/Z depth; E door; F light; G grill; H fridge; C register power; J demo sale; U curtains; 9 rocket view; K external driver view; 0 trench; T TV; M mirror; B audio; V effects; P rides; R rocket; L light; Esc exit.");glutMainLoop();
}
