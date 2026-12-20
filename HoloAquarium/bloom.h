#pragma once
namespace Tank {
// Screen-space projection of expanding spherical shells. Trail samples use
// the same drag and gravity as their heads, so the curve survives a frame drop.
struct Tint {int r,g,b;};
constexpr Tint orchid={31,31,30},ice={12,54,31},gold={31,41,11},pink={31,20,19},white={31,60,31},jade={7,62,21};
inline void rayPoint(int x,int y,Tint c,int a){
  if(!inside(x,y)||a<6)return;
  dirty[y/TILE]|=1u<<(x/TILE);
  shine(x,y,c.r*a>>8,c.g*a>>8,c.b*a>>8);
}
void halo(int x,int y,Tint c,int a,int r){
  if(a<8||x< -r||x>=W+r||y< -r||y>=W+r)return;
  if(cfg.density&&r==4)r=cfg.density==2?2:3;
  if(a<80)r=min(r,2);
  area(x-r,y-r,2*r+1,2*r+1);
  for(int j=-r;j<=r;j++)for(int i=-r;i<=r;i++){
    int rr=i*i+j*j;
    if(rr>r*r)continue;
    int l=(a*4)/(4+rr*2);
    shine(x+i,y+j,c.r*l>>8,c.g*l>>8,c.b*l>>8);
  }
}

// Each shell has an ascent, a decelerating primary burst and optional secondary stars.
constexpr Tint ruby={31,6,5},blue={5,18,31},violet={21,10,31},lemon={31,55,10},mint={5,61,23},orange={31,20,3};
const Tint spectrum[]={ruby,orange,lemon,mint,ice,blue,violet,orchid};
constexpr float TAU=6.2831853f;
#include "festival.h"
constexpr int STARCOUNT=120;
struct Spark {float vx,vy,life,phase,ox,oy,drop; Tint c; };
struct Shell {
 bool used;
 int kind;
 float age,duration,x,y,sx,wind,drag,gravity,span;
 Tint main;
 Spark stars[STARCOUNT];
};
Shell shells[4]={};
float nextFire=.12f;int sequence=0;
const uint8_t order[42]={31,32,36,1,2,9,35,26,13,4,33,17,6,27,38,7,15,18,34,3,30,16,41,10,20,21,39,12,22,5,37,24,14,8,40,25,19,23,11,28,29,42};
void burst(int m,int x,int y,float zoom,float delay){
 if(m>=31){festival(m,x,y,zoom,delay);return;}
 Shell *slot=&shells[0];
 for(auto &b:shells){if(!b.used){slot=&b;break;}if(b.age>slot->age)slot=&b;}
 Shell &b=*slot;
 b.used=true;b.kind=m;b.x=bound(x,46,434);b.y=bound(y,62,367);
 b.sx=clampf(b.x+between(-55,55),43,437);
 b.duration=.43f+.0011f*(480-b.y);b.age=-b.duration-delay;
 b.drag=1.62f;b.gravity=43;b.span=.49f;b.wind=between(-5,6);
 const Tint colors[]={orchid,orchid,gold,ice,blue,gold,white,ice,pink,ice,jade,white,lemon,pink,gold,violet,pink,ice,orchid,white,ice,gold,white,orchid,jade,ruby,gold,gold,orchid,ice,gold};
 b.main=colors[m];
 if(m==2||m==6||m==11||m==12||m==30){b.gravity=65;b.drag=1.38f;b.span=.78f;}
 if(m==3||m==9||(m>=13&&m<=18)||m==20){b.gravity=17;b.span=.21f;b.wind=1;}
 if(m==10||m==12){b.y=min(340.f,b.y+85);b.gravity=58;}
 if(m==19||m==11)b.y=max(65.f,b.y-65);
 if(m==24)b.span=.09f;
 b.gravity*=zoom;
 float scale=zoom*between(.92f,1.07f),roll=between(0,TAU);
 for(int i=0;i<STARCOUNT;i++){
   Spark &s=b.stars[i];float z=1.f-(i+.5f)/60;
   float a=i*2.3999632f+roll+between(-.018f,.018f);
   float v=sqrtf(1-z*z)*between(238,285);
   float f=i/120.f,t=TAU*f;
   s.ox=s.oy=0;s.drop=1;s.phase=between(0,TAU);s.life=between(1.4f,2.22f);
   s.c=i%7?b.main:white;
   float vx=v*cosf(a),vy=v*sinf(a);
   switch(m){
    case 1: if(i%4==0){vx*=.57f;vy*=.57f;s.c=i%8?pink:white;s.life*=.78f;}
      else if(i%5==0){s.c=ice;s.life+=.4f;s.drop=1.53f;}break;
    case 2: s.life+=.51f;s.drop=between(.77f,1.26f);if(i%8==0)s.c=orange;break;
    case 3: a=i<56?t*120/56:i<96?(i-56)*TAU/40:(i-96)*TAU/24;
      v=i<56?280:i<96?182:90;vx=v*cosf(a);vy=v*sinf(a);s.c=i<56?ice:i<96?orchid:jade;break;
    case 4: if(i%3){s.c=i%5?ruby:pink;}else {s.c=i%2?blue:ice;vx*=.46f;vy*=.46f;}break;
    case 5: a=(i/2)*TAU/60;v=i%2?275:178;vx=v*cosf(a);vy=v*sinf(a);s.c=i%2?gold:violet;s.life=i%2?2.1f:1.5f;break;
    case 6: a=(i%10)*.49f-3.78f+between(-.03f,.03f);v=between(175,287);vx=v*cosf(a);vy=v*sinf(a);s.c=i%3?white:lemon;s.life+=.23f;break;
    case 7: if(i<72){a=3.14159f+i*3.14159f/71;vx=212*cosf(a);vy=162*sinf(a);s.c=i%3?ice:violet;s.drop=.38f;}
      else{vx=((i%8)-3.5f)*39;vy=between(35,180);s.c=i%2?pink:ice;s.drop=1.1f;s.life+=.36f;}break;
    case 8: s.c=vx+.38f*vy>0?ice:ruby;break;
    case 9: if(i<73){a=i*TAU/73;vx=310*cosf(a);vy=66*sinf(a)-vx*.35f;s.c=i%4?gold:white;}
      else{vx*=.5f;vy*=.5f;s.c=i%2?blue:ice;}break;
    case 10: a=-2.74f+(i%24)*.102f;v=300-40*(i/24);vx=v*cosf(a);vy=v*sinf(a);s.c=i<24?gold:i<48?ice:i<72?blue:mint;break;
    case 11: vx=between(-250,250);vy=between(-47,25);s.drop=between(.63f,1.37f);s.c=i%5?white:ice;s.life+=.55f;break;
    case 12: a=-1.57f+(i%7-3)*.245f+between(-.028f,.028f);v=between(128,335);vx=v*cosf(a);vy=v*sinf(a);s.c=i%4?gold:white;break;
    case 13: vx=15*16*powf(sinf(t),3);vy=-15*(13*cosf(t)-5*cosf(2*t)-2*cosf(3*t)-cosf(4*t))-32;s.c=i%4?ruby:orchid;break;
    case 14: {int edge=i/12;float q=(i%12)/12.f,u=-1.5708f+edge*TAU/10,r=edge%2?116:281,rr=edge%2?281:116;
      vx=(1-q)*r*cosf(u)+q*rr*cosf(u+TAU/10);vy=(1-q)*r*sinf(u)+q*rr*sinf(u+TAU/10);s.c=i%4?gold:white;break;}
    case 15: {float wing=expf(cosf(t))-2*cosf(4*t)+.24f;
      vx=76*sinf(t)*wing;vy=-69*cosf(t)*wing+27;s.c=vy<0?orchid:ice;break;}
    case 16: v=158+94*cosf(5*t+1.57f);vx=v*cosf(t);vy=v*sinf(t);s.c=i%5?pink:white;break;
    case 17: {a=(i/20)*TAU/6;int k=i%20;float r=k<10?26*(k+1):150+((k-10)%5)*13;
      float branch=k<10?0:((k-10)%5+1)*(k<15?15:-15);
      vx=r*cosf(a)-branch*sinf(a);vy=r*sinf(a)+branch*cosf(a);s.c=k<10?white:ice;break;}
    case 18: v=35+4*(i/2);a=roll+.139f*(i/2)+(i%2)*3.14159f;vx=v*cosf(a);vy=v*sinf(a);s.c=i%2?pink:ice;break;
    case 19: vx=between(-245,180);vy=between(-92,145);s.drop=between(.67f,1.32f);s.c=i%3?ice:lemon;b.wind=-30;b.gravity=72;break;
    case 20: v=42+10*(i/5);a=roll+(i%5)*TAU/5+.074f*(i/5);vx=v*cosf(a);vy=v*sinf(a);s.c=spectrum[i%5+2];break;
    case 21: a=(i%12)*TAU/12+between(-.052f,.052f);v=between(93,287);vx=v*cosf(a);vy=v*sinf(a);s.c=i%2?gold:white;break;
    case 22: s.c=spectrum[(int)((atan2f(vy,vx)+3.1416f)*8/TAU)&7];break;
    case 23: s.c=i%2?orange:gold;break;
    case 24: s.life=between(1.9f,2.9f);s.drop=.25f;s.c=i%3?jade:gold;break;
    case 25: a=t*8;v=between(41,99);vx=185*cosf((i/15)*TAU/8)+v*cosf(a);vy=185*sinf((i/15)*TAU/8)+v*sinf(a);s.c=spectrum[i/15];break;
    case 26: case 27: {
      int count=m==26?7:12, g=i%count;
      a=g*TAU/count+roll;float r=m==26?96:between(88,138);
      if(i<count){vx=r*2.5f*cosf(a);vy=r*2.5f*sinf(a);s.c=gold;s.life=.89f;}
      else{s.ox=r*cosf(a);s.oy=r*sinf(a)+18;
        float q=(i/count)*TAU/(m==26?16:9);v=m==26?90:between(49,101);vx=v*cosf(q);vy=v*sinf(q);
        s.c=m==26?spectrum[g]:(i%3?gold:white);s.life=between(.84f,1.55f);}
      break;}
    case 28: a=roll+(i%11)*TAU/11+between(-.045f,.045f);v=between(196,279);vx=v*cosf(a);vy=v*sinf(a);s.c=i%2?orchid:gold;break;
    case 29: vx=530*(f-.5f);vy=84*sinf(t*3)+22*(i%3-1);s.c=i%3?ice:white;s.drop=.64f;break;
    case 30: a=t;v=between(192,272);vx=v*cosf(a);vy=-fabsf(v*sinf(a))*.7f;s.life=between(2,2.73f);s.c=i%5?gold:ruby;s.drop=between(.87f,1.28f);break;
   }
   s.ox*=zoom;s.oy*=zoom;s.vx=scale*vx;s.vy=scale*vy;
 }
}

void drawShell(Shell &b){
 b.age+=dt;if(b.age< -b.duration)return;
 if(b.age<0){
   float t=1+b.age/b.duration;
   for(int i=0;i<70;i++){
     float u=t-i*.0027f;if(u<0)break;
     float f=u*(1.65f-.65f*u);
     int x=int(b.sx+(b.x-b.sx)*u+2.4f*sinf(u*9.42478f));
     int y=int(479-(479-b.y)*f);
     rayPoint(x,y,gold,254-i*3);
     if(!(i%3))rayPoint(x+int(3*sinf(i*47.f)),y+2,b.main,209-i*3);
     if(!i){halo(x,y,b.main,315,9);halo(x,y,white,365,3);}
   }
   return;
 }
 int m=b.kind;
 if(b.age>3.25f){b.used=false;return;}
 if(b.age<.19f)halo(b.x,b.y,white,int(1060*(1-b.age/.19f)),24);
 bool split=m==26||m==27;
 int samples=b.span>.6f?32:b.span>.3f?24:13;
 if(cfg.density)samples=max(8,samples*(cfg.density==2?48:67)/100);
 int primary=split?(m==26?7:12):STARCOUNT;
 for(int stage=0;stage<=(int)split;stage++){
   float age=b.age-(stage?.68f:0.f); if(age<0)break;
   float ts[32],rad[32],fall[32],wind[32],sn[32],cs[32];
   float step=b.span/(samples-1);
   int n=0;
   for(;n<samples;n++){
     float t=age-n*step;if(t<0)break;
     ts[n]=t;rad[n]=(1-expf(-b.drag*t))/b.drag;fall[n]=b.gravity*t*t;wind[n]=b.wind*t*t;
     float a=m==20?t*2.2f:m==18?t*.84f:m==28?t*t*.33f:0;
     sn[n]=a?sinf(a):0;cs[n]=a?cosf(a):1;
   }
   for(int i=stage?primary:0;i<(stage?STARCOUNT:primary);i++){
     const auto &s=b.stars[i];if(age>s.life+min(.28f,b.span))continue;
     if(cfg.density==2&&!split&&m!=3&&m!=14&&m!=17&&m!=20&&(i*17%13)<4)continue;
     float pulse=sinf(s.phase+age*21);
     float sparkle=m==24?.48f+.48f*sinf(s.phase+age*7):.87f+.13f*pulse;
     float tail=(m==3||(m>=13&&m<=18)||m==20)?.58f:1.f;
     int x0=0,y0=0;bool prev=false;
     for(int k=0;k<n;k++){
       float t=ts[k];if(t>s.life)continue;
       float vx=s.vx,vy=s.vy;
       if(m==20||m==18||m==28){
         vx=s.vx*cs[k]-s.vy*sn[k];vy=s.vx*sn[k]+s.vy*cs[k];
       }
       float dx=(m==7&&i>=72?8*sinf(t*6+s.phase)*t:m==24?12*sinf(t*3+s.phase)*t:0);
       int x=int(.5f+b.x+s.ox+vx*rad[k]+wind[k]+dx);
       int y=int(.5f+b.y+s.oy+vy*rad[k]+fall[k]*s.drop);
       float fade=clampf((s.life-t)*1.54f,0,1)*clampf((s.life+.28f-age)*3.6f,0,1);
       int p=int((291-281*k/samples)*fade*sparkle*(k?tail:1.f));
       if(p<8)continue;
       Tint c=s.c;
       if(m==23)c=spectrum[(int(t*4)+i%2)%8];
       if(m==30&&t>1.04f)c=white;
       if(m==27&&stage&&pulse<-.68f)p/=4;
       if(m==24&&k>2)break;
       if(prev){
         int sx=x0-x,sy=y0-y,len=max(abs(sx),abs(sy));
         for(int q=1;q<len;q++)rayPoint(x+sx*q/len,y+sy*q/len,c,p*3/4);
       }
       prev=true;x0=x;y0=y;
       rayPoint(x,y,c,p);
       if(k==0){
         halo(x,y,c,p+p/3,4);
         rayPoint(x,y,white,p);
         if((i%9==0&&pulse>.61f)||(m==24&&pulse>.57f)){
           for(int q=2;q<=6;q++){
             rayPoint(x,y-q,c,p*2/q);rayPoint(x,y+q,c,p*2/q);
             if(q<5){rayPoint(x-q,y,c,p/q);rayPoint(x+q,y,c,p/q);}
           }
         }
       }else if(k<samples*2/3&&m!=24){
         rayPoint(x+1,y,c,p/3);rayPoint(x,y-1,c,p/3);
         if((m==2||m==6||m==30||m==27)&&k%6==2&&pulse>.1f)
           rayPoint(x+int(3*pulse),y+3+k/3,white,p);
       }
     }
   }
 }
}
bool picked(int m){return m>=1&&m<=42&&cfg.picks[m-1];}
int cursor=0,beatNo=0,lastKind=0,partner=0,third=0;
int rotatePick(int pos,int dir){
 for(int j=0;j<42;j++){
   pos=1+(pos-1+dir+42)%42;
   if(picked(pos))return pos;
 }
 return 1;
}
int nextKind(){
 if(cfg.style==44){cursor=rotatePick(cursor,1);return cursor;}
 if(cfg.style==43){int k=program[act];act=(act+1)%12;return k;}
 if(cfg.style)return cfg.style;
 int k=order[sequence];sequence=(sequence+1)%42;return k;
}
void launch(int x,int y,bool automatic=false){
 int m=nextKind();lastKind=m;partner=third=0;
 bool pair=cfg.density==2;
 int side=beatNo%2?1:-1;
 if(pair){
   int p=nextKind();partner=p;
   bool triple=(beatNo%3==2&&m<=30&&p<=30&&cfg.style!=0&&cfg.style!=44);
   int cx=bound(x,200,280),cy=bound(y,106,286);
   int gap=triple?135:106;
   float z1=m>=31?.52f:triple?.50f:.67f,z2=p>=31?.52f:triple?.50f:.67f;
   burst(m,cx-side*gap,cy+(triple?63:-16),z1,0);
   burst(p,cx+side*gap,cy+(triple?63:37),z2,.105f);
   if(triple){third=m;burst(m,cx,cy-43,.67f,.17f);}
   nextFire=(m>=31||p>=31)?2.23f:1.61f;
 }else{
   if(automatic){
     x=m>=31?random(220,261):240+side*random(37,81);
     y=m>=31?random(158,195):random(141,225);
   }
   burst(m,x,y,1,0);
   if(cfg.density==0)nextFire=m>=31?4.56f:between(2.25f,2.78f);
   else if(m>=31)nextFire=(m==32||m==39||m==42)?2.42f:1.89f;
   else nextFire=(m==26||m==27||m==2)?1.43f:between(1.02f,1.33f);
 }
 beatNo=(beatNo+1)%6;
}
void resetShow(){
 for(auto &b:shells)b.used=false;
 for(int i=0;i<4;i++)stages[i].lit=false;
 nextFire=.08f;cursor=sequence=act=beatNo=lastKind=partner=third=0;refresh=true;
}
void fireworks(){
 if(cfg.autoFire&&(nextFire-=dt)<=0)launch(240,176,true);
 for(int i=0;i<4;i++)if(stages[i].lit)drawFestival(stages[i]);
 for(auto &b:shells)if(b.used)drawShell(b);
}
}
