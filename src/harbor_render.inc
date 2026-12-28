// Procedural harbor and driver's cockpit; legacy geometry only.
namespace {
// [COCKPIT] المقصورة والعدادات؛ تحول إلى موضع الغواصة واتجاهها.
void cockpit(const State& s){Matrix m;tr(s.sub.x,s.sub.y,s.sub.z);rot(90-s.sub.yaw*180/pi,0,1,0);
 // Open viewing aperture: frame, lower hull, console and instrument panel.
 box(0,-1,0,3.9f,.22f,2.15f,gold);box(-1.8f,0,0,.22f,2.1f,2.1f,blue);box(0,1.13f,0,3.9f,.18f,2.15f,gold);
 for(float z:{-1.08f,1.08f}){box(0,-.55f,z,3.9f,.9f,.16f,blue);bar({-1.75f,-.05f,z},{1.8f,-.05f,z},.075f,gold);bar({1.8f,-.05f,z},{1.8f,1.05f,z},.095f,gold);}
 box(1.65f,-.42f,0,.60f,.68f,2.1f,road);box(1.34f,-.14f,0,.06f,.3f,1.9f,teal);
 for(float z:{-.67f,.67f}){Matrix q;tr(1.29f,-.08f,z);rot(-90,0,1,0);ring(0,0,0,.18f,.035f,cream);bar({0,0,.04f},{.12f*sinf(s.sub.speed*.2f),.12f*cosf(s.sub.speed*.2f),.04f},.018f,red);}
 {Matrix q;tr(.92f,-.22f,0);rot(90,0,1,0);ring(0,0,0,.31f,.055f,wood);bar({-.28f,0,0},{.28f,0,0},.045f,steel);bar({0,-.28f,0},{0,0,0},.045f,steel);}
 box(-.62f,-.65f,0,.65f,.25f,.7f,pink);box(-.96f,-.22f,0,.18f,.9f,.7f,pink);
 for(int i=0;i<5;i++)ell(1.27f,-.35f,-.6f+i*.3f,.045f,.055f,.055f,i%2?red:leaf);
}
}
// [HARBOR_DRAW] الأرصفة والغواصات والقارب والعوامات والمكتب.
void Scene::harbor(const State&s){
 box(25,.05f,26,42,.18f,34,{.18f,.61f,.65f});
 for(int j=0;j<24;j++)box(10+j*1.2f,.5f,12,1.14f,.6f,4,j%2?wood:Color{.54f,.32f,.15f});
 for(int i=0;i<16;i++)box(26,.5f,14+i*1.25f,3.3f,.6f,1.18f,wood);
 for(int i=0;i<9;i++){float x=10+i*3.3f;tube(x,0,14,.22f,1.7f,.22f,wood);ell(x,1.7f,14,.23f,.12f,.23f,cream);if(i<8&&i!=4)bar({x,1.35f,14},{x+3.3f,1.35f,14},.055f,cream);}
 if(s.camera==3&&!s.chaseView)cockpit(s);else submarine(s.sub.x,s.sub.y,s.sub.z,90-s.sub.yaw*180/pi,gold,s.sub.propeller/180);
 submarine(35,2+.2f*sinf(s.time),27,-40,pink,s.time);submarine(16,2+.18f*sinf(s.time+.8f),37,5,teal,s.time);
 {Vec p=patrol(s.patrolTime);Matrix m;tr(p.x,p.y,p.z);rot(cosf(.45f*s.patrolTime)>=0?0.f:180.f,0,1,0);ell(0,0,0,.85f,.55f,1.7f,red);box(0,.35f,0,1.25f,.22f,2.0f,cream);box(0,.78f,.3f,.85f,.7f,.8f,blue);pane(0,.84f,.72f,.72f,.45f);bar({0,1.13f,.3f},{0,1.8f,.3f},.045f,steel);ell(0,1.8f,.3f,.12f,.12f,.12f,gold);}
 for(float x:{11.f,39.f})for(float z:{19.f,39.f}){ell(x,.85f+.15f*sinf(s.time*1.5f+z),z,.55f,.7f,.55f,red);tube(x,1.5f,z,.1f,.6f,.1f,cream);}
 tube(39,0,12,1.5f,5.5f,1.2f,cream);tube(39,5.5f,12,1.65f,.5f,1.65f,blue);tube(39,6,12,1.4f,1.2f,1.4f,teal);tube(39,7.2f,12,1.7f,1.4f,.04f,red);
 // Furnished dock office: entrance on +Z, window panels, desk and charts.
 box(11,.2f,7.8f,5,.4f,4,wood);box(11,1.65f,5.95f,5,3.3f,.3f,cream);for(float x:{8.65f,13.35f})box(x,1.65f,7.8f,.3f,3.3f,4,teal);box(11,3.4f,7.8f,5.4f,.3f,4.4f,blue);
 for(float x:{9.3f,12.7f}){box(x,.65f,9.65f,1.6f,1.3f,.3f,teal);box(x,2.9f,9.65f,1.6f,.8f,.3f,teal);pane(x,1.9f,9.81f,1.55f,1.2f);}box(11,2.95f,9.65f,1.8f,.7f,.3f,blue);
 box(11,.85f,6.75f,4,1.3f,.9f,wood);box(11,1.55f,6.75f,4,.14f,.95f,cream);box(11,1.95f,6.6f,1.5f,.7f,.25f,road);box(11,1.95f,6.76f,1.2f,.5f,.05f,teal);for(int i=0;i<4;i++)ell(9.6f+i*.28f,1.66f,6.9f,.07f,.05f,.07f,i%2?red:leaf);
 ell(11,3.03f,7.8f,.30f,.14f,.30f,s.officeLamp?cream:road);
 for(float x:{15.f,32.f}){box(x,.7f,10,1.4f,.8f,1,wood);for(int i=0;i<3;i++)tube(x-.4f+i*.4f,1.1f,10,.12f,.5f,.12f,teal);}
}
