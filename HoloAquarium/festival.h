#pragma once
// Independent short tableaux. All measurements here are pixels and seconds.
// Each lift carries a sphere of stars. Trails sample earlier positions on
// the same trajectory and split into fading embers as their heads slow down.
struct Pearl {float dx,dy,life,seed,weight;Tint tint;};
struct Bouquet {
  int start,count,form;
  float x,y,sx,delay,rise,drag,gravity,drift,trail;
};
struct Festival {
  Pearl stars[360];
  Bouquet buds[10];
  float age;
  int size,count,kind;
  bool lit;
  float zoom,center;
};
Festival *stages=nullptr;
constexpr Tint amber={31,32,6},champagne={31,48,20},rose={31,10,17},azure={4,25,31};
int act=0;
const uint8_t program[]={31,36,35,33,38,34,41,39,37,40,32,42};
void bouquet(Festival &show,float x,float y,float sx,float delay,float radius,int count,int form,Tint outer,Tint core){
  // Limit simultaneous embers before sampling a sphere. Each layer still
  // covers its full solid angle and keeps its original launch time.
  if(cfg.density==2)count=max(12,count*38/100);
  else if(cfg.density==1)count=max(16,count*62/100);
  if(show.count>=10||show.size+count>360)return;
  auto &b=show.buds[show.count++];
  bool willow=form==32||form==39||form==42;
  float drag=willow?1.57f:2.08f;
  b={show.size,count,form,x,y,sx,delay,.37f+(480-y)*.00156f,drag,
     willow?43.f:27.f,between(-7,5),willow?.92f:(form==34?.14f:.52f)};
  float roll=between(0,TAU);
  for(int i=0;i<count;i++){
    auto &p=show.stars[show.size++];
    float a=roll+i*2.399963f+between(-.028f,.028f);
    float z=1-2.f*(i+.5f)/count;
    float v=radius*drag*sqrtf(1-z*z)*between(.92f,1.055f);
    p.tint=outer;p.seed=between(0,TAU);p.weight=between(.84f,1.18f);
    p.life=between(1.27f,1.97f);
    if(willow){p.life=between(2.21f,3.23f);p.weight=between(.77f,1.16f);}
    if(form==33){
      a=roll+(i%9)*TAU/9+between(-.045f,.045f);v=radius*drag*between(.68f,1.07f);
      p.tint=i%4?outer:core;
    }else if(form==39){
      a=between(-2.18f,-.97f);v=radius*drag*between(.27f,1.08f);
      p.tint=i%6?outer:core;
    }else if(i%4==0){
      v*=between(.35f,.54f);p.tint=core;p.life*=.73f;
    }else if(form==38&&i%7==0)p.tint=white;
    else if(form==32||form==42){if(i%6==2)p.tint=champagne;}
    p.dx=v*cosf(a);p.dy=v*sinf(a);
    if(form==39)p.dy*=.72f;
    if(form==42)p.dy*=.81f;
  }
}
void festival(int m,int x,int y,float zoom,float delay){
  int slot=0;
  for(int j=0;j<4;j++){
    if(!stages[j].lit){slot=j;break;}
    if(stages[j].age>stages[slot].age)slot=j;
  }
  auto &show=stages[slot];show.zoom=zoom;show.center=x;
  show.age=-delay;show.lit=true;show.count=show.size=0;show.kind=m;
  float cx=zoom<1?240:bound(x,150,330),cy=bound(y,121,280);
  switch(m){
   case 31:
    bouquet(show,cx,cy-9,240,0,146,156,31,champagne,ruby);
    for(int j:{-1,1})bouquet(show,cx+j*123,cy+90,240+j*48,.39f,73,66,31,ruby,gold);
    break;
   case 32: bouquet(show,cx,cy-31,238,0,177,222,32,amber,white);break;
   case 33:
    for(int j=-1;j<=1;j++)bouquet(show,cx+j*122,cy+abs(j)*80,240+82*j,.21f*(1+j),j?85:132,94,33,j?mint:champagne,j?gold:jade);
    break;
   case 34: bouquet(show,cx,cy,238,0,164,238,34,white,azure);break;
   case 35:
    for(int j:{-1,1})bouquet(show,cx+100*j,cy+10,240-130*j,.09f,95,106,35,ice,violet);
    break;
   case 36:
    bouquet(show,cx,cy-12,230,0,127,136,36,violet,pink);
    for(int j:{-1,1})bouquet(show,cx+133*j,cy+72,240+j*66,.16f,82,85,36,rose,white);
    break;
   case 37: bouquet(show,cx,cy,250,0,165,204,37,gold,lemon);break;
   case 38:
    for(int j=0;j<7;j++)bouquet(show,cx+(j-3)*57,cy+(j-3)*(j-3)*12,240+(j-3)*14,.115f*j,
                               j==3?84:52,49,38,spectrum[j],white);
    break;
   case 39:
    for(int j=-1;j<=1;j++)bouquet(show,cx+j*134,cy+77+abs(j)*25,240+61*j,.19f*abs(j),j?115:175,108,39,amber,white);
    break;
   case 40:
    bouquet(show,cx,cy+20,245,0,114,68,40,orange,gold);
    for(int j=0;j<9;j++){
      float a=j*TAU/9-.6f;
      bouquet(show,cx+101*cosf(a),cy+45+101*sinf(a),cx,.66f+.025f*j,between(34,58),32,44,j%2?pink:lemon,white);
    }break;
   case 41:
    for(int j=0;j<5;j++)bouquet(show,cx+(j-2)*78,cy+37*sinf(j*1.6f),80+80*j,.28f*j,71,63,41,j%2?azure:ice,champagne);
    break;
   case 42:
    bouquet(show,cx,cy-28,240,0,176,168,42,amber,ruby);
    for(int j:{-1,1}){
      bouquet(show,cx+133*j,cy+53,240+105*j,.18f,97,63,42,champagne,gold);
      bouquet(show,cx+69*j,cy+147,240+35*j,.48f,57,33,31,ruby,orange);
    }break;
  }
  if(zoom<1){
    for(int j=0;j<show.count;j++){
      auto &b=show.buds[j];b.x=x+(b.x-240)*zoom;b.y=cy+(b.y-cy)*zoom;
      b.sx=x+(b.sx-240)*zoom;b.gravity*=zoom;b.drift*=zoom;
    }
    for(int j=0;j<show.size;j++){show.stars[j].dx*=zoom;show.stars[j].dy*=zoom;}
  }
}
// Low fans. A small time offset between groups gives a travelling fan
// instead of a frozen, perfectly symmetrical ray pattern.
void fanBank(Festival &show,int from,int to,int height,int count,float start,float sweep,Tint c){
  if(show.zoom<1){
    from=show.center+(from-240)*show.zoom;to=show.center+(to-240)*show.zoom;
    height*=.74f;count=(count+1)/2;
  }
  if(cfg.density==1)count=count*3/4;
  for(int j=0;j<count;j++){
    float f=j/(count-1.f),t=show.age-start-f*sweep;
    if(t<0||t>1.42f)continue;
    float h=height*(1-.34f*fabsf(2*f-1));
    float vx=to-from+(f-.5f)*height*1.56f;
    for(int k=0;k<46;k++){
      float u=t-k*.014f;if(u<0)break;
      float d=u*(1.5f-.5f*u);
      int x=int(from+vx*d),y=int(477-h*u*(2.17f-1.08f*u));
      int a=int((303-6*k)*clampf((1.42f-t)*1.8f,0,1));
      if(!k)halo(x,y,c,a,5);
      rayPoint(x,y,c,a);rayPoint(x+1,y,c,a/2);
      int noise=(k*67+j*31+int(t*26))%17;
      rayPoint(x+(noise-8)*k/63,y+noise*k/38,noise<4?white:c,noise<11?a:a/4);
    }
  }
}
void lift(const Bouquet &b,float time){
  for(int j=0;j<60;j++){
    float u=(time-.004f*j)/b.rise;
    if(u<=0)break;
    int x=b.sx+(b.x-b.sx)*u+1.5f*sinf(u*10),y=478-(478-b.y)*u*(1.68f-.68f*u);
    if(!j)halo(x,y,champagne,360,7);
    rayPoint(x,y,champagne,290-j*4);
    if(j%2)rayPoint(x+((j*13)%7-3),y+j/7,amber,210-j*3);
  }
}
void lightBouquet(Festival &show,const Bouquet &b){
  float time=show.age-b.delay;
  if(time<0)return;
  float age=time-b.rise;
  if(b.form==44)age=time-1.02f;
  if(age<0){if(b.form!=44)lift(b,time);return;}
  if(age<.17f)halo(b.x,b.y,champagne,int(1350*(1-age/.17f)),b.count>100?28:13);
  if(age>3.65f)return;
  float r[23],fall[23],wind[23],ts[23],intensity[23];
  int n=0,total=b.trail>.7f?23:(b.trail<.2f?5:15);if(cfg.density)total=max(4,total*(show.zoom<1?43:63)/100);
  for(;n<total;n++){
    float t=age-n*b.trail/total;if(t<0)break;
    float q=1.f-n/(float)total;intensity[n]=343*q*q;
    ts[n]=t;r[n]=(1-expf(-b.drag*t))/b.drag;
    fall[n]=b.gravity*t*t;wind[n]=b.drift*t*t;
  }
  for(int i=0;i<b.count;i++){
    const Pearl &p=show.stars[b.start+i];
    if(age>p.life+.38f)continue;
    float pulse=sinf(p.seed+age*27);
    float glitter=b.form==34&&i%4?.16f+.84f*max(0.f,pulse):.87f+.13f*pulse;
    glitter*=clampf((p.life+.38f-age)*2.6f,0,1);
    if(glitter<.038f)continue;
    int px=0,py=0;
    for(int k=0;k<n;k++){
      float t=ts[k];
      if(intensity[k]*glitter<12)break;
      int x=int(.5f+b.x+r[k]*p.dx+wind[k]),y=int(.5f+b.y+r[k]*p.dy+fall[k]*p.weight);
      int a=int(intensity[k]*glitter*clampf((p.life-t)*2.77f,0,1));
      if(a<7){px=x;py=y;continue;}
      Tint color=p.tint;
      if(b.form==37&&t>.53f+.043f*p.seed)color=i%4?ruby:white;
      if(b.form==34&&t<.39f)color=azure;
      if(b.form==42&&t>1.61f)color=champagne;
      if(b.form==40&&t>.69f)a/=6;
      if(b.form==44&&pulse<-.2f)a/=4;
      if(k==0){
        halo(x,y,color,a,4);rayPoint(x,y,white,a*3/4);
        if(pulse>.78f&&i%4==1)halo(x,y,color,a,cfg.density?5:7);
      }else{
        int m=(i*173+k*31+int(age*24))%53;
        int dx=px-x,dy=py-y,len=max(abs(dx),abs(dy));
        int trail=a*(b.form==34||b.form==36||b.form==38?28:68)/100;
        if(b.trail>.7f&&m<18)trail/=4;
        for(int j=1;j<len&&trail>7;j++)rayPoint(x+dx*j/len,y+dy*j/len,color,trail);
        rayPoint(x,y,color,trail);
        if(m<32){
          int tx=x+(m-15)*(k+3)/49,ty=y+m*k*k/750;
          rayPoint(tx,ty,m<9?champagne:color,a);
          if(m<6)rayPoint(tx+1,ty,white,a/2);
        }
      }
      px=x;py=y;
    }
  }
}
void drawFestival(Festival &show){
  show.age+=dt*.84f;if(show.age<0)return;
  if(show.age>5.2f){show.lit=false;return;}
  for(int j=0;j<show.count;j++)lightBouquet(show,show.buds[j]);
  int m=show.kind;
  if(m==31||m==35||m==42){
    for(int j:{-1,1})fanBank(show,240+j*125,240+j*(m==35?0:102),m==35?208:123,11,.69f,.26f,m==35?white:gold);
    fanBank(show,240,240,162,13,1.04f,.15f,m==35?ice:champagne);
  }
  if(m==36||m==33||m==38)fanBank(show,240,240,191,21,.73f,.84f,m==33?jade:m==38?gold:rose);
  if(m==41||m==42)for(int j=0;j<5;j++)fanBank(show,64+88*j,64+88*j,102,7,1.24f+.2f*j,.21f,m==41?ice:amber);
}
