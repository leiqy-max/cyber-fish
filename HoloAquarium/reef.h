#pragma once
#include "lagoon.h"
#include "garden.h"

namespace Tank {
constexpr int W=480, TILE=24, N=W/TILE, TOTAL=W*W;
constexpr uint32_t FULL=(1u<<N)-1;
Arduino_ESP32QSPI bus(12,38,4,5,6,7);
Arduino_CO5300 panel(&bus,39,0,W,W,0,0,0,0);
uint16_t *base,*canvas,*stripe;
uint32_t previous[N]={}, dirty[N]={};
bool refresh=true;
struct Config {
  uint8_t scene=0, mirror=0, brightness=54, fish=8, bubbles=1, speed=100, style=0, autoFire=1;
  uint8_t garden=0, shoal=0, flipX=1, shrimp=6;
  uint8_t density=1,picks[42]={1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1};
} cfg;
float clockSec=0, dt=0;
inline int bound(int n,int low,int high){return n<low?low:n>high?high:n;}
inline float clampf(float x,float lo,float hi){return x<lo?lo:x>hi?hi:x;}
// Animation noise only. Pairing credentials use hardware randomness.
inline float unit(){
  static uint32_t a=esp_random()|1u;
  a^=a<<13;a^=a>>17;a^=a<<5;
  return (a>>8)*(1.0f/16777216.f);
}
inline float between(float a,float b){return a+(b-a)*unit();}
inline int indexOf(int x,int y){return y*W+x;}
inline bool inside(int x,int y){return (unsigned)x<W && (unsigned)y<W;}
inline uint16_t rgb(int r,int g,int b){return ((r&248)<<8)|((g&252)<<3)|(b>>3);}
inline uint16_t plusLight(uint16_t c,int r,int g,int b){
  return (bound((c>>11)+r,0,31)<<11)|(bound(((c>>5)&63)+g,0,63)<<5)|bound((c&31)+b,0,31);
}
inline void area(int x,int y,int w,int h){
  if(x>=W||y>=W||x+w<=0||y+h<=0)return;
  int l=bound(x,0,W-1)/TILE,r=bound(x+w-1,0,W-1)/TILE;
  uint32_t mask=((2u<<r)-1)&(FULL<<l);
  for(int i=bound(y,0,W-1)/TILE;i<=bound(y+h-1,0,W-1)/TILE;i++)dirty[i]|=mask;
}
inline void pixel(int x,int y,uint16_t c){if(inside(x,y))canvas[indexOf(x,y)]=c;}
inline void shine(int x,int y,int r,int g,int b){
  if(!inside(x,y))return;
  uint16_t &v=canvas[indexOf(x,y)];
  v=plusLight(v,r,g,b);
}
// Restore old moving regions, redraw, then transmit only the union of old and new tiles.
void beginFrame(){
  for(int j=0;j<N;j++){
    dirty[j]=0;
    uint32_t mask=refresh?FULL:previous[j];
    while(mask){
      int col=__builtin_ctz(mask), n=__builtin_ctz(~(mask>>col));
      int w=n*TILE;
      for(int y=j*TILE;y<(j+1)*TILE;y++){
        int offset=indexOf(col*TILE,y);
        if(cfg.scene)memset(canvas+offset,0,w*2);
        else memcpy(canvas+offset,base+offset,w*2);
      }
      mask&=~(((1u<<n)-1)<<col);
    }
  }
}
void present(){
  for(int j=0;j<N;j++){
    uint32_t mask=refresh?FULL:(previous[j]|dirty[j]);
    previous[j]=dirty[j];
    while(mask){
      int col=__builtin_ctz(mask),n=__builtin_ctz(~(mask>>col));
      int x=col*TILE,y=j*TILE,w=n*TILE;
      // Transform panel tiles only. Web taps, physics and previews share upright coordinates.
      for(int k=0;k<TILE;k++){
        const uint16_t *src=canvas+indexOf(x,y+(cfg.mirror?TILE-1-k:k));
        uint16_t *dst=stripe+k*w;
        if(!cfg.flipX)memcpy(dst,src,w*2);
        else for(int p=0;p<w;p+=2){
          uint32_t pair;
          memcpy(&pair,src+w-2-p,4);
          pair=(pair>>16)|(pair<<16);
          memcpy(dst+p,&pair,4);
        }
      }
      panel.draw16bitRGBBitmap(cfg.flipX?W-x-w:x,cfg.mirror?W-y-TILE:y,stripe,w,TILE);
      mask&=~(((1u<<n)-1)<<col);
    }
  }
  refresh=false;
}
struct Sprite { const uint16_t *data; int w,h; };
const Sprite sprites[]={{honeyPixels,86,52},{guppyPixels,86,46},{neonPixels,58,22},{barbPixels,62,36},{tetrasPixels,64,26},{sunPixels,84,46},{snowPixels,84,46},{emberPixels,64,26}};
struct Swimmer {
  float x,y,vx,vy,home,scale,phase,turn,speed;
  int species;
  float goal,level,timer,reaction,stroke,kick,glide,depth,depthGoal,drift,beat,power,face;
};
Swimmer school[18];
struct Air {float x,y,s,r,phase;};
Air air[18];
struct Crumb {float x,y,vy,t;};
Crumb crumbs[14]={};
float baitX=0,baitY=0,baitTime=0;
void feed(int x,int y){
  baitTime=6.5f;baitX=bound(x,57,421);baitY=bound(y,36,315);
  for(auto &p:crumbs)p={baitX+between(-22,22),baitY+between(-15,12),between(6,12),between(3.2f,6.3f)};
}
#include "shrimp.h"
void background(){
  if(cfg.garden==2)memcpy(base,reefPixels,TOTAL*2);
  else{
    // Pull back 8 percent, anchored to the substrate. Ease out at the sides
    // to retain edge detail without introducing a border in the grass.
    int sx[W];
    for(int x=0;x<W;x++){
      float u=(x-239.5f)/239.5f;
      sx[x]=bound(roundf(x+20.82f*u*(1-u*u*u*u)),0,W-1);
    }
    memset(base,0,38*W*2);
    for(int y=38;y<W;y++){
      const uint16_t *src=lawnPixels+((y-38)*479+220)/441*W;
      for(int x=0;x<W;x++)base[y*W+x]=src[sx[x]];
    }
  }
  if(cfg.garden==1)for(int i=0;i<TOTAL;i++){
    uint16_t c=base[i];
    int r=c>>11,g=(c>>5)&63,b=c&31;
    base[i]=((r*5/11)<<11)|((g*5/9)<<5)|min(31,b*2/3+g/4+r/9);
  }
  refresh=true;
  // Soft shafts in the top of the water. Preserve true black at the sides.
  for(int y=0;y<320;y++){
    float fade=(320-y)/320.0f;
    for(int x=0;x<W;x++){
      float u=(x-226+0.24f*y)/(98.0f+y*.21f);
      float t=1-u*u;
      if(t<=0)continue;
      float shafts=.47f+.24f*sinf(14*u)+.14f*sinf(24*u+1.2f)+.12f*sinf(47*u+3);
      float lum=t*fade*fade*shafts*1.4f;
      float d=unit();
      int i=indexOf(x,y);
      base[i]=plusLight(base[i],int(1.7f*lum+d),int(8*lum+d),int(6*lum+d));
    }
  }
}
void initSchool(int from=0){
  const uint8_t groups[5][18]={
    {4,5,4,6,4,1,7,7,4,5,6,4,1,7,4,5,6,4},
    {4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4},
    {5,6,1,5,1,6,5,6,1,5,6,1,5,1,6,5,6,1},
    {4,7,4,7,4,7,4,7,4,7,4,7,4,7,4,7,4,7},
    {0,1,2,2,3,3,3,1,5,6,4,7,4,3,7,1,5,6}
  };
  const int xy[18][3]={{120,140,1},{96,75,1},{170,118,1},{327,68,-1},{209,151,1},{273,193,-1},{341,131,-1},{399,107,-1},{69,167,1},{177,54,-1},{393,211,1},{254,82,1},{72,241,-1},{298,120,-1},{138,210,1},{402,48,-1},{199,247,-1},{310,249,1}};
  for(int i=0;i<18;i++){
    int k=groups[cfg.shoal][i];
    float v=k==4?36:k==7?27:k==1||k==5||k==6?20:24;
    float size=(k==4||k==7)?.74f:(k==0?.86f:.77f);
    size=(size+.044f*(i%3-1))*(cfg.fish>=14?.87f:1.f);
    if(i<from){school[i].scale=size;continue;}
    school[i]={(float)xy[i][0],(float)xy[i][1],v*xy[i][2],0,(float)xy[i][1],size,between(0,6.28f),(float)xy[i][2],v,k};
    auto &f=school[i];
    f.goal=clampf(f.x+f.vx*4,70,410);f.level=f.home+between(-23,23);
    f.depth=f.depthGoal=1;f.face=f.turn;f.reaction=between(.04f,.86f);
    f.timer=between(.3f,4);f.beat=f.drift=f.phase;
  }
}
void initReef(){
  background();initSchool();initShrimp();
  for(int i=0;i<18;i++)air[i]={(float)(i%3==0?68:i%3==1?415:166)+between(-17,17),between(0,380),between(24,53),between(1.5f,5.4f),between(0,6.28f)};
}
void drawFish(const Swimmer &f){
  const Sprite &s=sprites[f.species];
  bool fan=f.species==5||f.species==6||f.species==1;
  float phase=f.beat;
  float h=f.scale*f.depth, w=h*(.51f+.49f*sinf(1.5707963f*fabsf(f.turn)));
  int fw=int(s.w*w),fh=int(s.h*h),left=int(f.x)-fw/2;
  int top=int(f.y+1.45f*sinf(f.drift))-fh/2;
  area(left,top-15,fw+1,fh+31);
  float amplitude=.32f+f.power*.68f;
  float wag=sinf(phase)*amplitude, flap=cosf(phase)*amplitude;
  float tilt=clampf(f.vy*.014f,-.36f,.36f);
  for(int dx=0;dx<fw;dx++){
    float u=(dx+.5f)/fw;
    float tail=1-u, bend=tail*tail;
    int sx=bound(int((u+.032f*flap*tail*(1-u)*4)*s.w),0,s.w-1);
    int col=left+(f.turn>=0?dx:fw-1-dx);
    if((unsigned)col>=W)continue;
    int offset=roundf((wag*(fan?4.1f:2.5f)*bend-flap*tail*1.2f)*h+(u-.5f)*fw*tilt);
    int height=fh-int(bend*(1+flap)*1.7f);
    int y0=top+offset+(fh-height)/2;
    int step=(s.h<<12)/height;
    for(int dy=0,src=step/2;dy<height;dy++,src+=step){
      int row=y0+dy;
      uint16_t c=s.data[(src>>12)*s.w+sx];
      if(!c||(unsigned)row>=W)continue;
      canvas[row*W+col]=c;
    }
  }
}
void bubble(Air &p){
  p.y-=p.s*dt;
  if(p.y<-6){p.y=p.x<240?353:404;p.r=between(1.7f,5);}
  int x=int(p.x+7*sinf(p.phase+clockSec*1.6f)+4*sinf(p.y*.041f)),y=(int)p.y,r=roundf(p.r);
  area(x-r-1,y-r-1,2*r+3,2*r+3);
  for(int j=-r;j<=r;j++)for(int i=-r;i<=r;i++){
    int k=i*i+j*j;
    if(k>(r+1)*r)continue;
    if(k>=r*(r-1))shine(x+i,y+j,1,j>=0?26:15,j>=0?21:13);
    else if(j>0)shine(x+i,y+j,0,3,3);
  }
  shine(x-r/2,y-r/2,27,60,31);
  if(r>=4)shine(x-r/2+1,y-r/2-1,15,48,27);
}
// Gentle lateral current moves the tips above the planted bed.
void sway(){
  if(cfg.garden==2)return;
  static const int zone[][4]={{6,193,72,72},{123,193,94,78},{321,168,157,86}};
  for(int i=0;i<3;i++){
    int x=zone[i][0],y=zone[i][1],w=zone[i][2],h=zone[i][3];
    float a=sinf(clockSec*.92f+i*.54f)*2.4f+sinf(clockSec*.41f)*.65f;
    area(x,y,w,h);
    for(int j=0;j<h;j++){
      int dx=roundf(a*(1.f-j/(float)h));
      int p=(y+j)*W+x;
      if(dx)memcpy(canvas+p+abs(dx),base+p+abs(dx)-dx,2*(w-2*abs(dx)));
    }
  }
}
// Plan individually timed strokes and glides. Compute steering from a snapshot so
// a turn travels through the group instead of making every fish reverse at once.
void swim(){
  const float step=dt*.76f;
  float accelX[18],accelY[18];
  for(int i=0;i<cfg.fish;i++){
    Swimmer &f=school[i];
    bool tetra=f.species==4||f.species==7||f.species==2;
    bool feeding=baitTime>0 && baitTime<6.5f-f.reaction;
    f.timer-=step;
    if(f.timer<=0 || ((f.x<65&&f.goal<65)||(f.x>415&&f.goal>415))){
      float sign=f.vx<0?-1.f:1.f;
      if(f.x<116)sign=1;
      else if(f.x>364)sign=-1;
      else if(unit()<(tetra?.17f:.29f))sign=-sign;
      f.goal=clampf(f.x+sign*between(85,260),69,411);
      f.level=clampf(.38f*f.home+.62f*f.y+between(-67,70),43,255);
      f.timer=between(2.7f,6.8f);
      f.depthGoal=between(.87f,1.06f);
    }
    if((f.stroke-=step)<=0){
      f.stroke=between(.8f,tetra?2.2f:3.1f);
      f.kick=between(.54f,1.25f);
      f.glide=unit()<(tetra?.15f:.31f)?.07f:between(.4f,.86f);
    }
    f.kick*=1.f/(1.f+step*(tetra?2.9f:1.85f));
    float cruise=f.speed*(f.glide+f.kick);
    float dx=f.goal-f.x;
    float vx=clampf(dx*.74f,-cruise,cruise);
    float vy=clampf((f.level-f.y)*.41f,-12,12)+2.3f*sinf(f.drift);
    float sepX=0,sepY=0,match=0,packX=0,packY=0,social=0;
    for(int j=0;j<cfg.fish;j++)if(j!=i){
      const Swimmer &o=school[j];
      float x=o.x-f.x,y=o.y-f.y;
      if(fabsf(x)>164||fabsf(y)>100)continue;
      float px=x+.43f*(o.vx-f.vx),py=y+.43f*(o.vy-f.vy);
      float r=px*px+py*py*3.35f;
      float space=tetra&&o.species==f.species?50:63;
      if(r<space*space){
        float push=1.f-r/(space*space);
        sepX-=px*push*.93f;
        sepY-=(py+(fabsf(py)<3?(i<j?4.f:-4.f):0))*push*1.8f;
      }
      if(tetra&&o.species==f.species){
        float weight=1-(x*x+2.4f*y*y)/26900.f;
        if(weight>0){
          match+=o.vx*weight;packX+=x*weight;packY+=y*weight;social+=weight;
        }
      }
    }
    if(feeding){
      float tx=baitX+cosf(f.drift*.54f+i*2.4f)*(21+6*(i%4));
      float ty=baitY+sinf(f.drift*.68f+i*2.4f)*(17+i%5*4);
      vx=clampf((tx-f.x)*1.54f,-87,87);
      vy=clampf((ty-f.y)*1.19f,-49,49);
      sepX*=.48f;sepY*=.52f;
    }else if(social>0){
      float join=1.f/(.98f+social);
      vx+=(match-social*vx+packX*.21f)*join*.78f;
      vy+=packY*join*.32f;
    }
    vx+=sepX;vy+=sepY;
    if(f.x<79)vx=max(vx,(79-f.x)*.91f);
    if(f.x>401)vx=min(vx,(401-f.x)*.91f);
    if(f.y<44)vy=max(vy,(44-f.y)*.9f);
    if(f.y>265&&!feeding)vy=min(vy,(265-f.y)*.46f);
    accelX[i]=clampf((vx-f.vx)*(feeding?3.3f:2.45f),-115,115);
    accelY[i]=clampf((vy-f.vy)*2.3f,-74,74);
  }
  for(int i=0;i<cfg.fish;i++){
    auto &f=school[i];
    f.vx+=step*accelX[i];f.vy+=step*accelY[i];
    f.x=clampf(f.x+step*f.vx,38,442);f.y=clampf(f.y+step*f.vy,30,376);
    // Hysteresis keeps hovering fish from flipping in response to tiny currents.
    if(f.vx*f.face<-5.6f)f.face=-f.face;
    f.turn+=clampf(f.face-f.turn,-step*4.45f,step*4.45f);
    f.depth+=(f.depthGoal-f.depth)*step*.62f;
    f.drift+=step*(.64f+.03f*(i%7));
    float effort=clampf(.014f*fabsf(f.vx)+.012f*fabsf(f.vy)+.51f*f.kick,0,1);
    f.power+=(effort-f.power)*step*5;
    f.beat+=step*(3.15f+f.power*(f.species==4?12.f:8.1f));
    if(f.beat>6.283185f)f.beat-=6.283185f;
  }
}
void aquarium(){
  sway();
  if(cfg.garden!=2)shrimpBed();
  if(cfg.bubbles)for(auto &p:air)bubble(p);
  for(int i=0;i<20;i++){
    int x=int(240+195*sinf(i*9.47f+clockSec*.035f)), y=(int)(i*83+clockSec*4)%350;
    int l=(int)(4+3*sinf(i+clockSec*1.5f));
    area(x,y,1,1);shine(x,y,l/2,l*2,l);
  }
  if(baitTime>0){
    baitTime-=dt;baitY+=dt*8.5f;
    for(auto &p:crumbs)if((p.t-=dt)>0){
      p.y+=dt*p.vy;p.x+=sinf(clockSec*3+p.vy)*dt*3;
      int x=p.x,y=p.y;
      area(x-1,y-1,4,4);pixel(x,y,0xffca);pixel(x+1,y,0xfc61);pixel(x,y+1,0xfca4);
    }
  }
  swim();
  for(int i=cfg.fish-1;i>=0;i--)drawFish(school[i]);
}
}
