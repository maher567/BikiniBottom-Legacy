// Procedural study of a barrel-shaped cartoon restaurant. No imported models.
namespace {
constexpr Color brass{.76f,.55f,.19f}, darkWood{.30f,.16f,.08f}, steel{.56f,.66f,.69f};
// [ROOF] القطاع المنحني للسقف وإحداثيات إكساء الخشب.
void roofStrip(float a,float b,float z0,float z1,Color c){color(c);glBegin(GL_QUADS);glNormal3f(cosf((a+b)/2),sinf((a+b)/2),0);for(float z:{z0,z1}){float u=z==z0?a:b,v=z==z0?b:a;glTexCoord2f(u*3,z*.35f);glVertex3f(-24+8*cosf(u),4.8f+3.5f*sinf(u),z);glTexCoord2f(v*3,z*.35f);glVertex3f(-24+8*cosf(v),4.8f+3.5f*sinf(v),z);}glEnd();}
void restaurantSign(){
 // 5x7 hand-authored bitmap letters extruded as small blocks.
 const char* glyph[]={"10001100101010011000101001001010001","11110100011000111110101001001010001","10001100011000110001100011000101110","01111100001000001110000010000111110","11111001000010000100001000010000100","10001100010101000100001000010000100","01110100011000111111100011000110001","11110100011000111110100011000111110"};
 const int word[]={0,1,2,3,4,5,-1,0,1,6,7};
 box(-24,6.1f,25.30f,8.8f,1.65f,.22f,darkWood);box(-24,6.1f,25.44f,8.45f,1.34f,.10f,gold);
 for(int i=0;i<11;i++)if(word[i]>=0)for(int y=0;y<7;y++)for(int x=0;x<5;x++)if(glyph[word[i]][y*5+x]=='1')box(-27.9f+i*.72f+x*.12f,6.47f-y*.12f,25.53f,.112f,.112f,.08f,red);
}
// [CASH_DISPLAY] رسم رقم الشاشة من سبعة قطاعات هندسية.
void saleDigit(int digit,float x,float y){const unsigned masks[]={0x3f,6,0x5b,0x4f,0x66,0x6d,0x7d,7,0x7f,0x6f};const float pos[][4]={{0,.12f,.14f,.025f},{.075f,.06f,.025f,.12f},{.075f,-.06f,.025f,.12f},{0,-.12f,.14f,.025f},{-.075f,-.06f,.025f,.12f},{-.075f,.06f,.025f,.12f},{0,0,.14f,.025f}};for(int i=0;i<7;i++)if(masks[digit]&(1u<<i))box(x+pos[i][0],y+pos[i][1],14.735f,pos[i][2],pos[i][3],.022f,cream);}
void burger(float x,float y,float z){ell(x,y,z,.29f,.10f,.29f,gold);ell(x,y+.12f,z,.31f,.045f,.31f,leaf);ell(x,y+.19f,z,.29f,.065f,.29f,darkWood);ell(x,y+.27f,z,.29f,.12f,.29f,gold);}
void restaurantTable(float x,float z){table(x,z,.4f);tube(x,1.67f,z,.38f,.035f,.38f,cream);burger(x,1.77f,z);tube(x+.55f,1.66f,z,.12f,.36f,.15f,red);bar({x+.55f,2.02f,z},{x+.62f,2.24f,z},.025f,cream);}
}
void Scene::restaurant(const State&s){
 // Structure: enclosed barrel roof, plank walls, real entrance and glazed windows.
 box(-24,.2f,17.5f,16,.4f,15,wood);
 for(int i=0;i<16;i++)for(int j=0;j<15;j++)box(-31.5f+i,.41f,10.5f+j,.97f,.025f,.97f,(i+j)%2?cream:Color{.75f,.52f,.30f});
 for(float x:{-31.75f,-16.25f})for(int i=0;i<15;i++)box(x,2.4f,10.5f+i,.5f,4.8f,.98f,i%2?wood:Color{.53f,.28f,.12f});
 for(int i=0;i<16;i++)box(-31.5f+i,2.4f,10.25f,.98f,4.8f,.5f,i%2?wood:Color{.53f,.28f,.12f});
 for(float x:{-28.75f,-19.25f}){box(x,.6f,24.75f,6.5f,1.2f,.5f,wood);box(x,4.3f,24.75f,6.5f,1,.5f,wood);for(float dx:{-3.1f,0.f,3.1f})box(x+dx,2.6f,24.75f,.18f,2.8f,.32f,brass);}
 box(-24,4.25f,24.75f,3,1.1f,.5f,wood);box(-24,.15f,25.7f,3.3f,.3f,1.3f,wood);
 {Matrix m;tr(-25.5f,.4f,25);rot(s.door*95,0,1,0);box(1.5f,1.6f,0,3,3.2f,.25f,teal);box(1.5f,2.25f,.14f,1.7f,.85f,.045f,blue);ell(2.65f,1.5f,.2f,.12f,.12f,.12f,gold);}
 for(int k=0;k<32;k++){float a=k*pi/32,b=(k+1)*pi/32;if(grainTexture){glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,grainTexture);}roofStrip(a,b,10,25,k%2?wood:Color{.49f,.25f,.11f});glDisable(GL_TEXTURE_2D);for(float z:{10.f,25.f}){color(wood);glBegin(GL_TRIANGLES);glNormal3f(0,0,z==25?1:-1);glVertex3f(-24,4.8f,z);glVertex3f(-24+8*cosf(a),4.8f+3.5f*sinf(a),z);glVertex3f(-24+8*cosf(b),4.8f+3.5f*sinf(b),z);glEnd();}}
 for(float z:{10.1f,14.5f,20.5f,25.1f})for(int k=0;k<24;k++){float a=k*pi/24,b=(k+1)*pi/24;bar({-24+8*cosf(a),4.8f+3.5f*sinf(a),z},{-24+8*cosf(b),4.8f+3.5f*sinf(b),z},.16f,brass);}
 // Brass facade trim and baseboard, inside the existing structural envelope.
 for(float x:{-31.7f,-16.3f}){box(x,.26f,17.5f,.14f,.22f,14.7f,brass);box(x,4.65f,17.5f,.14f,.22f,14.7f,brass);}
 restaurantSign();
 for(int i=0;i<6;i++){float x=-31+i*2.8f;bar({x,8.1f,25.2f},{x,9.2f,25.2f},.045f,steel);box(x+.3f,9.0f,25.2f,.6f,.42f,.045f,i%2?red:teal);}
 // [DINING] الطاولات والكاشير وعداد المبيعات والدرج.
 // Dining room, service counter and a clear passage on the east side into the kitchen.
 restaurantTable(-28,20);restaurantTable(-20,20);
 box(-26.5f,1.0f,14.9f,10,1.2f,1.2f,teal);box(-26.5f,1.67f,14.9f,10.1f,.16f,1.3f,cream);
 box(-24,1.90f,14.9f,1.1f,.4f,.75f,road);box(-24,2.20f,14.62f,.92f,.50f,.12f,steel);box(-24,2.2f,14.70f,.74f,.35f,.04f,s.cashOn?leaf:road);
 if(s.cashOn){unsigned amount=(s.sales%200)*5;glPushAttrib(GL_ALL_ATTRIB_BITS);glDisable(GL_LIGHTING);for(int i=0;i<3;i++){saleDigit(amount%10,-23.77f-i*.23f,2.2f);amount/=10;}glPopAttrib();}box(-24,1.79f,15.16f+.48f*s.drawer,.85f,.16f,.42f,steel);if(s.drawer>.1f)box(-24,1.89f,15.16f+.48f*s.drawer,.48f,.05f,.25f,gold);
 for(int i=0;i<6;i++)box(-24.35f+i*.14f,2.12f,15.14f,.1f,.05f,.14f,cream);
 box(-29.3f,3.5f,14.9f,3.7f,.95f,.12f,darkWood);for(int i=0;i<3;i++){box(-30.45f+i*1.1f,3.5f,15,.9f,.70f,.06f,cream);burger(-30.45f+i*1.1f,3.38f,15.3f);}
 // [KITCHEN_DRAW] الشواية والمغسلة والثلاجة، والجزء الدوار يتبع s.fridge.
 // Kitchen: grill, sink, utensils, shelves and opening refrigerator.
 box(-29,1.0f,11.35f,3,1.2f,1.5f,steel);box(-29,1.67f,11.35f,3,.14f,1.5f,road);
 for(int i=0;i<9;i++)box(-30.2f+i*.3f,1.77f,11.35f,.07f,.05f,1.28f,s.grillOn?red:steel);
 if(s.grillOn){for(int i=0;i<3;i++)burger(-30+i,1.85f,11.35f);}
 box(-25,1.0f,11.25f,3.6f,1.2f,1.3f,teal);box(-25,1.66f,11.25f,3.6f,.13f,1.3f,cream);ell(-25,1.75f,11.25f,.61f,.09f,.42f,steel);bar({-25,1.73f,10.8f},{-25,2.2f,10.8f},.065f,steel);bar({-25,2.2f,10.8f},{-25,2.2f,11.15f},.065f,steel);
 for(float y:{2.5f,3.5f}){box(-25,y,10.85f,3.6f,.13f,.65f,wood);for(int i=0;i<4;i++)tube(-26.2f+i*.78f,y+.08f,10.9f,.16f,.32f,.18f,i%2?teal:cream);}
 box(-30.7f,1.05f,12.95f,1.2f,1.3f,2.1f,wood);box(-30.7f,1.75f,12.95f,1.25f,.13f,2.1f,cream);for(int i=0;i<3;i++)tube(-30.7f,1.83f,12.25f+i*.62f,.17f,.35f,.17f,steel);
 box(-19,1.72f,10.72f,2.2f,2.65f,.24f,steel);for(float x:{-20.0f,-18.0f})box(x,1.72f,11.5f,.2f,2.65f,1.55f,cream);for(float y:{.48f,1.44f,2.4f,3.f})box(-19,y,11.5f,2.2f,.14f,1.55f,cream);
 for(int i=0;i<3;i++)tube(-19.6f+i*.60f,1.55f,11.4f,.18f,.38f,.18f,i%2?red:leaf);
 {Matrix m;tr(-20.1f,.4f,12.25f);rot(-s.fridge*88,0,1,0);box(1.1f,1.32f,0,2.2f,2.65f,.17f,cream);box(1.86f,1.35f,.14f,.12f,.75f,.12f,steel);}
 for(float x:{-28.f,-20.f}){bar({x,7,19},{x,5,19},.055f,steel);tube(x,4.75f,19,.65f,.28f,.25f,s.restaurantLamp?gold:steel);ell(x,4.74f,19,.35f,.13f,.35f,s.restaurantLamp?cream:road);}
 // Outdoor plaza, flags, umbrella seating and path.
 for(int i=0;i<12;i++)box(-35+i*2, .06f,27.1f,1.8f,.12f,1.4f,cream);
 for(float x:{-34.f,-13.f}){restaurantTable(x,30);tube(x,1.65f,30,.065f,1.7f,.065f,wood);tube(x,3.35f,30,2.0f,.65f,.08f,x<-20?pink:teal);}
 // [CURTAINS] عرض الستائر يتناقص تدريجيا حسب s.curtain.
 // Curtain panels slide toward the sides, with pleats.
 for(float cx:{-28.75f,-19.25f}){bar({cx-3.05f,3.9f,24.43f},{cx+3.05f,3.9f,24.43f},.06f,brass);float w=3.f-2.50f*s.curtain;for(int side:{-1,1})for(int i=0;i<12;i++){float x=cx+side*(3.0f-w*(i+.5f)/12);box(x,2.57f,24.40f+.035f*(i%2),w/12+.01f,2.55f,.075f,i%2?purple:pink);}}
 // Transparent front glazing drawn after opaque interior geometry.
 for(float x:{-28.75f,-19.25f})pane(x,2.5f,25,6.1f,2.6f);
}
