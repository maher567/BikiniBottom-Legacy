// Local planar mirror: reflects the very same furniture geometry, limited by a stencil aperture.
namespace {
void mirrorQuad(){glBegin(GL_QUADS);glNormal3f(0,0,1);glVertex3f(-1.5f,.85f,-4.05f);glVertex3f(1.5f,.85f,-4.05f);glVertex3f(1.5f,3.15f,-4.05f);glVertex3f(-1.5f,3.15f,-4.05f);glEnd();}
// [MIRROR] قناع Stencil، إعادة رسم الأثاث منعكسا، ومستوى القص.
void homeMirror(const State& s){
 box(0,2.0f,-4.12f,3.24f,2.54f,.12f,wood);
 GLint bits=0;glGetIntegerv(GL_STENCIL_BITS,&bits);
 if(!bits||!s.mirrorOn||s.camera!=1||!HomeLayout::inside(s.player.x,s.player.z)){color({.45f,.69f,.73f});mirrorQuad();return;}
 glPushAttrib(GL_ALL_ATTRIB_BITS);
 glEnable(GL_STENCIL_TEST);glStencilMask(0xff);glStencilFunc(GL_ALWAYS,1,0xff);glStencilOp(GL_KEEP,GL_KEEP,GL_REPLACE);
 glColorMask(0,0,0,0);glDepthMask(0);mirrorQuad();
 // Reset only visible mirror depth and draw reflected copies behind the plane.
 glStencilMask(0);glStencilFunc(GL_EQUAL,1,0xff);glStencilOp(GL_KEEP,GL_KEEP,GL_KEEP);
 glDepthMask(1);glDepthFunc(GL_ALWAYS);glDepthRange(1,1);mirrorQuad();glDepthRange(0,1);glDepthFunc(GL_LESS);glColorMask(1,1,1,1);
 glDisable(GL_LIGHTING);glDepthMask(0);color({.32f,.49f,.53f});mirrorQuad();glDepthMask(1);glEnable(GL_LIGHTING);
 const GLdouble clip[]={0,0,-1,-4.05};glClipPlane(GL_CLIP_PLANE0,clip);glEnable(GL_CLIP_PLANE0);
 {Matrix reflected;tr(0,0,-8.10f);sc(1,1,-1);homeShell();homeFurniture(s);homeDoorGeometry(s);}
 glDisable(GL_CLIP_PLANE0);
 glDepthFunc(GL_ALWAYS);glDisable(GL_LIGHTING);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glColor4f(.47f,.76f,.83f,.20f);mirrorQuad();
 // Store the physical mirror plane depth so later geometry cannot appear behind it.
 glPopAttrib();
}
}
