#pragma once
// Fields of view are 480 x 480. Each ledge is a small patch of a grass
// blade, a stem or the carpet. Reserve the landing patch before takeoff.
struct Ledge {int x,y,run;float slope;};
constexpr Ledge grass[]={
  {144,403,22,-.14f},{273,429,26,.11f},{392,410,22,-.24f},
  {72,442,22,.12f},{314,380,13,-.27f},{207,383,16,-.21f},
  {348,451,18,-.16f},{435,388,12,-.19f},{175,451,22,.14f},{53,401,14,.23f},
  {228,415,14,.22f},{416,449,16,-.12f},{117,434,14,-.22f},
  {350,414,12,-.12f},{239,453,16,.1f},{301,311,12,-.57f},
  {213,309,12,.43f},{103,306,12,-.37f},{365,346,11,-.51f},
  {421,271,12,.43f},{246,364,13,-.29f},{73,275,11,.46f}
};
constexpr int LEDGES=sizeof(grass)/sizeof(grass[0]);
struct Shrimp {
  float x,y,slope,phase,pace,turn;
  float goal,speed,pause,wait,fromX,fromY,fromSlope,landing,arc,elapsed,duration;
  float afloat,curl;
  int perch,target,face;
  bool backwards;
};
Shrimp colony[10];
int lastPicked=-1;
float nextMove=0;
bool pendingSwim=false;
float grassY(int perch,float x){
  const auto &p=grass[perch];
  return p.y+p.slope*(x-p.x)+1.25f*sinf((x-p.x)*.16f);
}
void initShrimp(){
  lastPicked=-1;nextMove=0;pendingSwim=false;
  for(int i=0;i<10;i++){
    auto &a=colony[i];a={};
    a.perch=a.target=i;a.x=a.goal=grass[i].x;a.y=grass[i].y;
    a.slope=grass[i].slope;a.phase=between(0,6);a.pause=between(.15f,2.3f);
    a.turn=a.face=(i%3==0?-1:1);
    a.wait=between(5,10)+4.7f*i;
  }
}
bool leaveGrass(int i,bool startled){
  Shrimp &a=colony[i];if(a.duration>0)return false;
  int dest=-1;float best=-1000;
  for(int j=0;j<LEDGES;j++){
    if(j==a.perch)continue;
    const auto &p=grass[j];
    float dx=p.x-a.x,dy=p.y-a.y,r=dx*dx+dy*dy;
    if(fabsf(dx)<32||r<2500||r>24025)continue;
    bool busy=false;
    for(int k=0;k<cfg.shrimp;k++)if(k!=i){
      const auto &b=colony[k];
      if(j==b.target||(fabsf(p.x-b.x)<44&&fabsf(p.y-b.y)<17)||
         (abs(p.x-grass[b.target].x)<40&&abs(p.y-grass[b.target].y)<17))busy=true;
    }
    if(busy)continue;
    float merit=between(0,65)+(dx*a.face*(startled?-1:1)>0?32:0);
    if(p.y>370)merit+=a.y<370?65:10;
    if(startled&&dy<-36)merit+=25;
    if(merit>best){best=merit;dest=j;}
  }
  if(dest<0)return false;
  a.target=dest;a.fromX=a.x;a.fromY=a.y;a.fromSlope=a.slope;
  const auto &p=grass[dest];
  a.landing=p.x+between(-4,4);a.elapsed=0;
  a.backwards=startled&&((a.landing-a.x)*a.face<0);
  if(!a.backwards)a.face=a.landing>a.x?1:-1;
  a.arc=between(30,56)+(startled?24:0);
  a.duration=(startled?1.33f:1.93f)+fabsf(a.x-a.landing)*.004f;
  a.pause=0;a.speed=0;nextMove=between(3.7f,6.6f);
  return true;
}
void nudgeShrimp(){
  if(!cfg.shrimp||cfg.garden==2||cfg.scene)return;
  for(int i=0;i<cfg.shrimp;i++)if(colony[i].duration>0){pendingSwim=true;return;}
  pendingSwim=false;
  for(int k=0;k<cfg.shrimp;k++){
    int pick=(lastPicked+1+k)%cfg.shrimp;
    if(leaveGrass(pick,true)){lastPicked=pick;break;}
  }
}
void crawl(int i,float dtS){
  auto &a=colony[i];
  a.phase+=dtS;
  if(a.phase>62.832f)a.phase-=62.832f;
  if(a.duration<=0){
    a.wait-=dtS;
    if(nextMove<=0&&a.wait<=0&&!leaveGrass(i,false))a.wait=3;
  }
  if(a.duration>0){
    a.elapsed+=dtS;
    float u=clampf(a.elapsed/a.duration,0,1);
    float f=a.backwards?1-(1-u)*(1-u)*(1-u):u*u*(3-2*u);
    float h=4*u*(1-u),endY=grassY(a.target,a.landing);
    float wave=sinf(15.708f*u);
    a.x=a.fromX+(a.landing-a.fromX)*f;
    a.y=a.fromY+(endY-a.fromY)*f-a.arc*h*(1.33f-.66f*u)+wave*h*2;
    a.afloat=clampf(h*2.55f,0,1);
    float tilt=(a.backwards?-.34f:.46f)*(2*u-1)*a.face+.05f*wave;
    a.slope=(1-a.afloat)*(a.fromSlope+(grass[a.target].slope-a.fromSlope)*f)+tilt*a.afloat;
    a.curl=(a.backwards?1.2f:.75f)*sinf(3.14159f*min(1.f,u*4.3f))+
           (.13f+.10f*wave)*a.afloat;
    if(u>=1){
      a.duration=0;a.perch=a.target;a.goal=a.x=a.landing;a.y=endY;
      a.curl=a.afloat=0;a.pause=between(.8f,2.4f);a.wait=between(25,51);
    }
  }else{
    const auto &p=grass[a.perch];
    if((a.pause-=dtS)<=0){
      float step=between(5,14)*a.face;
      if(unit()<.13f||fabsf(a.x+step-p.x)>p.run)step=-step;
      a.goal=clampf(a.x+step,p.x-p.run,p.x+p.run);
      a.face=a.goal>a.x?1:-1;
      a.pause=between(3.4f,8.4f);
    }
    a.speed+=(clampf((a.goal-a.x)*2.1f,-5.4f,5.4f)*fabsf(a.turn)-a.speed)*dtS*5;
    a.x+=dtS*a.speed;a.y=grassY(a.perch,a.x);
    a.slope+=(p.slope+.10f*cosf((a.x-p.x)*.16f)-a.slope)*dtS*4;
    a.curl=.09f+.08f*sinf(a.phase*2.6f);
  }
  a.pace+=dtS*(1.8f+fabsf(a.speed)*1.71f+a.afloat*14);
  a.turn+=clampf(a.face-a.turn,-dtS*4.5f,dtS*4.5f);
}
inline void tintAt(int x,int y,uint16_t ink,int opacity){
  if(opacity<=0||!inside(x,y))return;
  // Only repaint tiles touched by the shell, legs or whiskers.
  dirty[y/TILE]|=1u<<(x/TILE);
  uint16_t &dst=canvas[indexOf(x,y)];
  uint32_t a=(dst|(uint32_t(dst)<<16))&0x07e0f81f;
  uint32_t b=(ink|(uint32_t(ink)<<16))&0x07e0f81f;
  uint32_t c=((a*(32-opacity)+b*opacity)>>5)&0x07e0f81f;
  dst=(uint16_t)(c|(c>>16));
}

// Anatomical coordinates run from the tail at -20 to the rostrum at +20.
// Project the segmented abdomen and legs separately so the tail can curl
// while the head, eyes and whiskers follow the direction of travel.
void graze(int i){
  const auto &a=colony[i];
  const bool red=!(i&1),night=cfg.garden==1;
  const uint16_t tip=red?rgb(255,148,103):rgb(181,194,167);
  const uint16_t limb=red?rgb(200,39,19):rgb(47,48,35);
  const uint16_t dark=red?rgb(93,6,3):rgb(6,12,12);
  float h=(.90f+.055f*(i%3))*(a.perch>=15?.88f:1.f);
  float w=h*(.52f+.48f*fabsf(a.turn))*(a.turn<0?-1:1);
  float flick=a.curl;
  const float t=a.phase,air=a.afloat;
  float nod=(1-air)*(.43f+.48f*sinf(t*6.1f));
  int x=roundf(a.x);
  auto fx=[&](float u){return a.x+w*u;};
  auto fy=[&](float u,float v){return a.y+a.slope*w*u+h*v;};
  auto mark=[&](float u,float v,uint16_t ink,int k){
    tintAt(roundf(fx(u)),roundf(fy(u,v)),ink,k);
  };
  // Thin, antialiased jointed limbs and flagella.
  auto line=[&](float u,float v,float q,float r,uint16_t ink,int k){
    float xx=fx(u),yy=fy(u,v),dx=fx(q)-xx,dy=fy(q,r)-yy;
    bool hor=fabsf(dx)>fabsf(dy);
    int steps=max(1,int(max(fabsf(dx),fabsf(dy))+.5f));
    dx/=steps;dy/=steps;
    for(int j=0;j<=steps;j++,xx+=dx,yy+=dy){
      int ix=int(xx+.5f),iy=int(yy+.5f);
      if(hor){
        int lo=int(yy),m=int((yy-lo)*k);
        tintAt(ix,lo,ink,k-m);tintAt(ix,lo+1,ink,m);
      }else{
        int lo=int(xx),m=int((xx-lo)*k);
        tintAt(lo,iy,ink,k-m);tintAt(lo+1,iy,ink,m);
      }
    }
  };
  if(air<.4f){
    for(int j=-13;j<=13;j++)mark(j,7,0,int(7*(1-air)));
  }
  float sweep=3*sinf(t*2.4f+i),b=-2.1f+nod;
  line(14,b,24,b-6+sweep*.4f,limb,29);
  line(24,b-6+sweep*.4f,33,b-10+sweep,tip,27);
  line(33,b-10+sweep,39,b-10+sweep*1.5f,tip,19);
  line(15,b,23,b+.5f-sweep*.6f,dark,24);
  line(23,b+.5f-sweep*.6f,33,b+4-sweep,tip,26);
  line(16,b,21,b-8-sweep*.65f,tip,23);
  // Five pairs of walking legs, ventilating swimmerets, and two feeding claws.
  for(int k=0;k<5;k++){
    float u=1.3f+k*2.1f,beat=sinf(a.pace+2.51f*k);
    float knee=u+(k-2)*.88f+beat-2.6f*air;
    float foot=knee+(k-2)*.88f+beat-2.5f*air;
    float ground=7.4f-2.3f*air-min(1.f,fabsf(a.speed)*.2f)*max(0.f,beat);
    line(u,1,knee,4.9f,limb,29);line(knee,4.9f,foot,ground,dark,26);
    mark(foot,ground,tip,20);
    float paddle=1.4f*sinf(t*(air>0?16.f:6.f)+k*1.4f);
    line(-2*k,1,-2*k-1.5f+paddle,3.3f+air+paddle*.37f,limb,20);
  }
  for(int k=0;k<2;k++){
    float d=sinf(8*t+k*3),reach=14+2.1f*d-4.4f*air;
    line(10,1.5f,12+k,4.5f,limb,31);
    line(12+k,4.5f,reach,5.3f+1.8f*d,tip,30);
  }
  // The uropods spread with the tail stroke and fold forward on recoil.
  float tail=1.55f+5.3f*flick;
  for(int j=-2;j<=2;j++){
    float out=-20.6f+abs(j)*.57f+5.4f*flick;
    line(-14.3f,tail,out,tail+j*(1+air*.38f)+4.3f*flick, j==-2?tip:j==2?dark:limb,30);
  }
  line(13,b,20,b-1.3f,limb,32);line(14,b-1,19,b-1.6f,tip,26);
  // Thin translucent dorsal ridge, deep ventral pigment and mottled plates.
  for(int col=x-18;col<=x+18;col++){
    float u=(col-a.x)/w;
    if(u< -15.5f||u>15.7f)continue;
    float z=clampf((-u-2)*.077f,0,1);
    float back=-5.6f+6.2f*z*z+5.3f*flick*z*z;
    float belly=2.65f-.8f*z+5.3f*flick*z*z;
    if(u>0){
      float q=u/15.7f;
      back=-5.55f+.98f*q+q*nod;
      belly=3.75f-5.57f*q*q*q+q*nod;
    }
    float top=fy(u,back),bot=fy(u,belly);
    for(int row=int(top);row<=int(bot);row++){
      float depth=clampf((row+.5f-top)/(bot-top),0,1);
      int noise=(int((u+26)*3.1f)*47+int(depth*12)*31+i*13)&15;
      bool joint=u<0&&((int(17+u+depth*1.7f)%3)==0);
      int alpha=int(32*min(1.f,min(row+1-top,bot-row)));
      int light=int((1-depth)*55)+noise+(joint?9:0);
      int gloss=depth<.20f?int((.20f-depth)*360):0;
      uint16_t color;
      if(red){
        int r=bound(143+light*2-(joint?33:0),0,255);
        color=rgb(night?r*4/5:r,6+light/4+gloss,6+noise/2+gloss*3/4+(night?14:0));
      }else{
        int p=5+light/2+gloss-(joint?14:0);
        color=rgb(max(0,p),p+5,p+(night?18:2));
      }
      tintAt(col,row,color,(red?alpha:alpha*29/32));
    }
  }
  line(-8,-4.6f,0,-5.1f,tip,18);
  line(1,-4.8f,10,-4.5f+nod,tip,27);
  line(1,-4.5f,3,1.1f,dark,14);
  mark(13,b-.4f,0,32);mark(12,b,0,32);mark(13,b+.6f,0,32);
  mark(12,b-1,0xffff,29);
  if(air<.28f)for(int k=-13;k<=14;k+=4){
    for(int j=7;j>=3+(k+13)%3;j--){
      int px=roundf(fx(k))+(7-j)/3,py=roundf(fy(k,j));
      if(inside(px,py))tintAt(px,py,base[indexOf(px,py)],int(25*(1-air)));
    }
  }
}
void shrimpBed(){
  float d=dt*.76f;nextMove-=d;
  if(pendingSwim)nudgeShrimp();
  for(int i=0;i<cfg.shrimp;i++)crawl(i,d);
  for(int pass=0;pass<2;pass++)for(int i=0;i<cfg.shrimp;i++)
    if((colony[i].duration>0)==(pass!=0))graze(i);
}
