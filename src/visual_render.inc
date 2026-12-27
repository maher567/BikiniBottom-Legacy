// Fixed-function visual layers. They are approximations, not physical light transport.
namespace {
void waterBackdrop(){
 glPushAttrib(GL_ALL_ATTRIB_BITS);glDisable(GL_LIGHTING);glDisable(GL_FOG);glDisable(GL_DEPTH_TEST);glDisable(GL_TEXTURE_2D);glDisable(GL_BLEND);glDepthMask(0);
 glMatrixMode(GL_PROJECTION);glLoadIdentity();glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 glBegin(GL_QUADS);glColor3f(.035f,.26f,.38f);glVertex3f(-1,-1,0);glVertex3f(1,-1,0);glColor3f(.22f,.72f,.77f);glVertex3f(1,1,0);glVertex3f(-1,1,0);glEnd();glPopAttrib();
}
void contactPatch(float x,float z,float rx,float rz){
 glBegin(GL_TRIANGLE_FAN);glColor4f(.09f,.18f,.19f,contactAlpha(0));glVertex3f(x,-.035f,z);
 glColor4f(.09f,.18f,.19f,contactAlpha(1));for(int i=0;i<=32;i++){float a=2*pi*i/32;glVertex3f(x+rx*cosf(a),-.035f,z+rz*sinf(a));}glEnd();
}
void seabedEffects(const State& s){
 glPushAttrib(GL_ALL_ATTRIB_BITS);glDisable(GL_LIGHTING);glDisable(GL_TEXTURE_2D);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(0);
 // Dense vertex grid samples the animated pattern. Roads and raised floors occlude it.
 glBegin(GL_QUADS);for(int x=-43;x<43;x++){for(int z=-43;z<43;z++){if(!causticSand(x+.5f,z+.5f))continue;for(auto p:{Vec{float(x),0,float(z)},Vec{float(x),0,float(z+1)},Vec{float(x+1),0,float(z+1)},Vec{float(x+1),0,float(z)}}){glColor4f(.85f,1,.86f,causticAlpha(p.x,p.z,s.time));glVertex3f(p.x,-.045f,p.z);}}}glEnd();
 contactPatch(-31,-28,6.2f,6.0f);contactPatch(-18,-30,5.8f,5.2f);contactPatch(-10.8f,-20,4.7f,4.2f);contactPatch(-39,-12,5.5f,4.8f);contactPatch(-24,17.5f,10.8f,10.4f);contactPatch(25,-26,9,4);contactPatch(12,-19,4.6f,4.6f);contactPatch(31,-1,5.4f,5.4f);
 glPopAttrib();
}
}
