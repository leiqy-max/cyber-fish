#pragma once
#include <qrcode.h>
namespace Tank {
WebServer web(80);
Preferences prefs;
uint16_t *preview;
String ssid,secret;
bool saved=false,online=false,needsSave=false;
uint32_t changedAt=0;
constexpr uint32_t SAVE_MS=2400;
struct Field { const char *name;uint8_t *value;int low,high; };
Field fields[]={
  {"scene",&cfg.scene,0,1},{"mirror",&cfg.mirror,0,1},{"brightness",&cfg.brightness,5,100},
  {"fish",&cfg.fish,1,18},{"bubbles",&cfg.bubbles,0,1},{"speed",&cfg.speed,50,160},
  {"style",&cfg.style,0,44},{"autoFire",&cfg.autoFire,0,1},
  {"flipX",&cfg.flipX,0,1},{"garden",&cfg.garden,0,2},{"shoal",&cfg.shoal,0,4},{"shrimp",&cfg.shrimp,0,10},{"density",&cfg.density,0,2}
};
void loadSettings(){
  saved=prefs.begin("floatlight",false);
  if(saved&&prefs.getBytesLength("options34")==sizeof(cfg)){
    prefs.getBytes("options34",&cfg,sizeof(cfg));
  }else if(saved&&prefs.getBytesLength("options31")==12){
    prefs.getBytes("options31",&cfg,12);
    changedAt=millis();needsSave=true;
  }else if(saved&&prefs.getBytesLength("options3")==11){
    prefs.getBytes("options3",&cfg,11);
    changedAt=millis();needsSave=true;
  }else if(saved&&prefs.getBytesLength("options2")==8){
    prefs.getBytes("options2",&cfg,8);
    cfg.mirror=0;cfg.flipX=1;
    changedAt=millis();needsSave=true;
  }
  for(auto &f:fields)*f.value=bound(*f.value,f.low,f.high);
  int total=0;
  for(auto &v:cfg.picks){v=(v!=0);total+=v;}
  if(!total)memset(cfg.picks,1,42);
  if(saved)secret=prefs.getString("wifi","");
}
void changed(){
  needsSave=true;changedAt=millis();
}
void applyConfig(Config before){
  if(!memcmp(&before,&cfg,sizeof(cfg)))return;
  if(before.scene!=cfg.scene)resetShow();
  if(before.mirror!=cfg.mirror||before.flipX!=cfg.flipX)refresh=true;
  if(before.garden!=cfg.garden)background();
  if(before.shrimp!=cfg.shrimp)initShrimp();
  if(cfg.scene||cfg.garden==2)pendingSwim=false;
  if(before.shoal!=cfg.shoal)initSchool();
  else if(before.fish!=cfg.fish)initSchool(min(before.fish,cfg.fish));
  if(before.brightness!=cfg.brightness)panel.setBrightness((cfg.brightness*255+50)/100);
  if(cfg.scene&&(cfg.style!=before.style||cfg.density!=before.density||memcmp(cfg.picks,before.picks,42))){
    resetShow();launch(240,183);
  }else if(cfg.scene&&cfg.autoFire&&!before.autoFire)nextFire=.05f;
  changed();
}
void state(){
  char info[365],picks[43]={};
  for(int i=0;i<42;i++)picks[i]='0'+cfg.picks[i];
  snprintf(info,sizeof(info),"{\"scene\":%d,\"mirror\":%d,\"brightness\":%d,\"fish\":%d,\"bubbles\":%d,\"speed\":%d,\"style\":%d,\"autoFire\":%d,\"flipX\":%d,\"garden\":%d,\"shoal\":%d,\"shrimp\":%d,\"density\":%d,\"picks\":\"%s\",\"playing\":[%d,%d,%d]}",
    cfg.scene,cfg.mirror,cfg.brightness,cfg.fish,cfg.bubbles,cfg.speed,cfg.style,cfg.autoFire,cfg.flipX,cfg.garden,cfg.shoal,cfg.shrimp,cfg.density,picks,lastKind,partner,third);
  web.sendHeader("Cache-Control","no-store");
  web.send(200,"application/json",info);
}
int number(const String &s,int hi){
  if(!s.length()||s.length()>3)return -1;
  int v=0;
  for(char c:s){if(c<'0'||c>'9')return -1;v=v*10+(c-'0');}
  return v<=hi?v:-1;
}
void control(){
  if(web.header("X-Tank")!="1"){web.send(403,"text/plain","required header");return;}
  if(web.hasArg("nudge")){
    if(web.arg("nudge")!="1"){web.send(400,"text/plain","range");return;}
    nudgeShrimp();state();return;
  }
  if(web.hasArg("tap")){
    int x=number(web.arg("x"),479),y=number(web.arg("y"),479);
    if(x<0||y<0||number(web.arg("tap"),1)!=cfg.scene){web.send(400,"text/plain","invalid target");return;}
    if(cfg.scene){launch(x,y);}else feed(x,y);
    state();return;
  }
  Config prev=cfg;
  if(web.hasArg("picks")){
    String bits=web.arg("picks");
    if(bits.length()!=42||bits.indexOf('1')<0){web.send(400,"text/plain","empty list");return;}
    for(char ch:bits)if(ch!='0'&&ch!='1'){web.send(400,"text/plain","invalid list");return;}
    for(int i=0;i<42;i++)cfg.picks[i]=bits[i]-'0';
    cfg.style=44;cfg.autoFire=1;
    applyConfig(prev);state();return;
  }
  if(web.hasArg("skip")){
    int action=number(web.arg("skip"),2);
    if(action<0||!cfg.scene||cfg.style!=44){web.send(400,"text/plain","playlist");return;}
    int m=lastKind?lastKind:rotatePick(0,1);
    if(action==0)m=rotatePick(m,-1);
    else if(action==1)m=rotatePick(m,1);
    else{
      int pool[42],k=0;
      for(int i=1;i<=42;i++)if(picked(i)&&i!=m)pool[k++]=i;
      if(k)m=pool[random(k)];
    }
    resetShow();cursor=m-1;launch(240,180);state();return;
  }
  if(web.hasArg("cable")){
    int rear=number(web.arg("cable"),1);
    if(rear<0){web.send(400,"text/plain","range");return;}
    cfg.flipX=rear;cfg.mirror=!rear;applyConfig(prev);state();return;
  }
  for(auto &f:fields)if(web.hasArg(f.name)){
    int v=number(web.arg(f.name),f.high);
    if(v<f.low){web.send(400,"text/plain","range");return;}
    *f.value=v;
    if(f.value==&cfg.style&&(v==44||v==43||v==0))cfg.autoFire=1;
    applyConfig(prev);state();return;
  }
  web.send(400,"text/plain","unknown option");
}
int pairing=0;
uint32_t pairingAt=0;
void drawCode(esp_qrcode_handle_t qr){
  int n=esp_qrcode_get_size(qr),scale=400/(n+8);
  int pad=(480-n*scale)/2;
  memset(canvas,0,TOTAL*2);
  for(int y=pad-4*scale;y<480-pad+4*scale;y++)
    for(int x=pad-4*scale;x<480-pad+4*scale;x++){
      bool dark=x>=pad&&y>=pad&&x<pad+n*scale&&y<pad+n*scale&&esp_qrcode_get_module(qr,(x-pad)/scale,(y-pad)/scale);
      canvas[y*480+x]=dark?0:0xffff;
    }
  for(int j=0;j<2;j++)for(int y=448;y<455;y++)for(int x=210+j*34;x<235+j*34;x++)
    pixel(x,y,pairing==j+1?0x5ffc:0x39e7);
  refresh=true;present();
}
void pairPage(int page){
  pairing=page;pairingAt=millis();refresh=true;
  if(!page)return;
  String code=page==1?String("WIFI:T:WPA;S:")+ssid+";P:"+secret+";;":String("http://")+WiFi.softAPIP().toString()+"/";
  esp_qrcode_config_t q={drawCode,6,ESP_QRCODE_ECC_MED};
  if(esp_qrcode_generate(&q,code.c_str())!=ESP_OK)pairing=0;
}
void frame(){
  if(pairing){web.send(204,"text/plain","");return;}
  for(int y=0;y<160;y++)for(int x=0;x<160;x++)preview[y*160+x]=canvas[(3*y+1)*W+3*x+1];
  web.sendHeader("Cache-Control","no-store");
  web.setContentLength(51200);
  web.send(200,"application/octet-stream","");
  web.sendContent((const char*)preview,51200);
}
void startNetwork(){
  WiFi.mode(WIFI_AP);
  uint64_t mac=ESP.getEfuseMac();
  char suffix[5];snprintf(suffix,sizeof(suffix),"%02X%02X",(unsigned)(mac>>32)&255,(unsigned)(mac>>40)&255);
  ssid=String("HoloTank-")+suffix;
  if(secret.length()!=10){
    secret="";
    const char abc[]="ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
    for(int i=0;i<10;i++)secret+=abc[esp_random()&31];
    if(saved)prefs.putString("wifi",secret);
  }
  online=WiFi.softAP(ssid.c_str(),secret.c_str(),6,0,4);
  if(online)WiFi.AP.setDefault();
  const char *keys[]={"X-Tank"};
  web.collectHeaders(keys,1);
  web.on("/",HTTP_GET,[](){web.sendHeader("Cache-Control","no-store");web.send_P(200,"text/html; charset=utf-8",remotePage);});
  web.on("/state",HTTP_GET,state);
  web.on("/frame",HTTP_GET,frame);
  web.on("/control",HTTP_POST,control);
  web.onNotFound([](){web.send(404,"text/plain","Not found");});
  if(online)web.begin();
}
void keyScan(){
  static bool down=false;
  static uint32_t start=0;
  bool pressed=digitalRead(18)==LOW;
  if(pressed&&!down){down=true;start=millis();}
  if(!pressed&&down){
    down=false;uint32_t length=millis()-start;Config prev=cfg;
    if(length<35)return;
    if(pairing){pairPage(pairing==1&&length<3000?2:0);return;}
    if(length>=3000){pairPage(1);return;}
    if(length>=750)cfg.mirror^=1;
    else if(length>=35)cfg.scene^=1;
    applyConfig(prev);
  }
}
void persist(){
  if(needsSave&&saved&&millis()-changedAt>SAVE_MS){
    needsSave=prefs.putBytes("options34",&cfg,sizeof(cfg))!=sizeof(cfg);
    changedAt=millis();
  }
}
// USB diagnostic client executes local HTTP requests via the actual server.
volatile bool testing=false;
void checkHttp(void *arg){
  char cmd=(char)(uintptr_t)arg;
  NetworkClient client;
  const char *resource=cmd=='H'?"/":cmd=='V'?"/frame":cmd=='S'?"/state":"/control";
  const char *data=cmd=='A'?"scene=0":cmd=='F'?"scene=1":cmd=='B'?"tap=0&x=235&y=150":
    cmd=='L'?"tap=1&x=237&y=151":cmd=='X'?"brightness=255":cmd=='Q'?"fish=8":cmd=='Z'?"fish=9":"";
  char op[27];
  if(cmd>='a'&&cmd<='z'){snprintf(op,sizeof(op),"style=%d",cmd-'a'+1);data=op;}
  if(cmd>='3'&&cmd<='6'){snprintf(op,sizeof(op),"style=%d",cmd-'3'+27);data=op;}
  const char *extra="789!@#$%^&*+~";
  if(const char *k=strchr(extra,cmd)){snprintf(op,sizeof(op),"style=%d",31+int(k-extra));data=op;}
  if(cmd=='0')data="style=0";
  if(cmd=='R')data="cable=1";
  if(cmd=='P')data="cable=0";
  if(cmd=='J')data="garden=1";
  if(cmd=='K')data="garden=0";
  if(cmd=='Y')data="shoal=1";
  if(cmd=='M')data="shoal=0";
  if(cmd=='C')data="shrimp=0";
  if(cmd=='I')data="shrimp=10";
  if(cmd=='[')data="picks=000000000000000000000000000000000000000000";
  if(cmd==']')data="picks=010000000000100000000000000000010001000000";
  if(cmd=='|')data="picks=111111111111111111111111111111111111111111";
  if(cmd=='<')data="density=0";
  if(cmd=='=')data="density=1";
  if(cmd=='>')data="density=2";
  if(cmd==':')data="skip=1";
  if(cmd==',')data="autoFire=0";
  if(cmd=='.')data="autoFire=1";
  if(cmd=='N')data="nudge=1";
  if(cmd=='G')data="shrimp=6";
  bool post=resource[1]=='c';
  if(client.connect(IPAddress(127,0,0,1),80,1100)||client.connect(WiFi.softAPIP(),80,1100)){
    client.printf("%s %s HTTP/1.1\r\nHost: 192.168.4.1\r\nConnection: close\r\nX-Tank: 1\r\nContent-Type: application/x-www-form-urlencoded\r\nContent-Length: %u\r\n\r\n%s",post?"POST":"GET",resource,(unsigned)strlen(data),data);
    uint32_t start=millis();int size=0;String head;char buf[512];
    while((client.connected()||client.available())&&millis()-start<6000){
      if(!client.available()){delay(3);continue;}
      int got=client.read((uint8_t*)buf,sizeof(buf));
      if(got<=0)continue;
      if(head.length()<520&&cmd!='V')head.concat(buf,got);
      else if(head.length()==0)head.concat(buf,min(got,30));
      size+=got;
    }
    int split=head.indexOf("\r\n\r\n");
    String body=(split>=0&&cmd!='H'&&cmd!='V')?head.substring(split+4):String("");
    Serial.printf("HTTP %c code=%d bytes=%d %s\n",cmd,head.substring(9,12).toInt(),size,body.c_str());
    client.stop();
  }else Serial.printf("HTTP local connect failed errno=%d ip=%s default=%d\n",errno,WiFi.softAPIP().toString().c_str(),WiFi.AP.isDefault());
  testing=false;vTaskDelete(nullptr);
}
// USB frame sequence for inspecting motion. Only the planted bed can be
// recorded. Allocate PSRAM on demand and release it after readout or timeout.
constexpr int FRAMES=28, ROWS=216, SAMPLES=ROWS*W;
uint16_t *clip=nullptr;
int clipN=0;
uint32_t stamps[FRAMES],clipStart=0;
void dropClip(){free(clip);clip=nullptr;clipN=0;}
void sampleBed(){
  if(!clip)return;
  uint32_t age=millis()-clipStart;
  if(pairing||cfg.scene||cfg.garden==2||!Serial||age>26000){dropClip();return;}
  if(clipN>=FRAMES||age<clipN*119u)return;
  memcpy(clip+clipN*SAMPLES,canvas+TOTAL-SAMPLES,SAMPLES*2);
  stamps[clipN++]=age;
  if(clipN==5)nudgeShrimp();
  if(clipN==FRAMES)Serial.println("BED READY");
}
void recordBed(){
  if(pairing||cfg.scene||cfg.garden==2||!cfg.shrimp){Serial.println("BED OFF");return;}
  dropClip();clip=(uint16_t*)ps_malloc(FRAMES*SAMPLES*2);
  clipStart=millis();Serial.println(clip?"BED START":"BED ERROR");
}
void sendBed(){
  if(!clip||clipN!=FRAMES||pairing){Serial.println("BED OFF");return;}
  Serial.println("BED BEGIN");Serial.write((uint8_t*)stamps,sizeof(stamps));
  for(int i=0;i<FRAMES*ROWS;i++)if(Serial.write((uint8_t*)(clip+i*W),W*2)!=W*2)break;
  dropClip();Serial.println("BED END");
}
void usb(){
  if(!Serial.available()||testing)return;
  int ch=Serial.read();
  if(ch=='?')Serial.printf("AP %s %s http://%s/ NVS=%u\n",ssid.c_str(),secret.c_str(),WiFi.softAPIP().toString().c_str(),saved);
  else if(ch=='W') {pairPage(1);Serial.printf("QR %d\n",pairing);}
  else if(ch=='U') {pairPage(2);Serial.printf("QR %d\n",pairing);}
  else if(ch=='E') {pairPage(0);Serial.printf("QR %d\n",pairing);}
  else if(ch=='1'||ch=='2'){Config before=cfg;cfg.scene=ch-'1';applyConfig(before);Serial.printf("MODE %d\n",cfg.scene);}
  else if(ch=='T')recordBed();
  else if(ch=='O')sendBed();
  else if(ch=='D'){
    Serial.print("BEGIN565\n");
    for(int y=0;y<W;y++)if(Serial.write((uint8_t*)(canvas+y*W),W*2)!=W*2)break;
    Serial.print("\nEND565\n");
  }else if(ch>0&&strchr("HVSAFBLXQZRPJKYMCIGN[]|<=>:,.abcdefghijklmnopqrstuvwxyz03456789!@#$%^&*+~",ch)){
    testing=true;
    if(xTaskCreate(checkHttp,"local-http",6144,(void*)(uintptr_t)ch,1,nullptr)!=pdPASS)testing=false;
  }
}
}
