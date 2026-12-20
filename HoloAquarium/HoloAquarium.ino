#include <Arduino_GFX_Library.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <esp_random.h>
#include "reef.h"
#include "bloom.h"
#include "remote.h"
#include "controller.h"

using namespace Tank;
void stopWithError(const char *what){
  for(;;){Serial.printf("HoloTank ERROR %s\n",what);delay(1800);}
}
void setup(){
  pinMode(18,INPUT_PULLUP);
  Serial.setTxBufferSize(4096);
  Serial.begin(115200);
  Serial.setTxTimeoutMs(250);
  if(!psramFound())stopWithError("OPI PSRAM");
  stages=(Festival*)heap_caps_calloc(4,sizeof(Festival),MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
  if(!stages)stages=(Festival*)ps_calloc(4,sizeof(Festival));
  base=(uint16_t*)ps_malloc(2*TOTAL);
  canvas=(uint16_t*)ps_malloc(2*TOTAL);
  stripe=(uint16_t*)heap_caps_malloc(TILE*W*2,MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
  preview=(uint16_t*)ps_malloc(51200);
  if(!stages||!base||!canvas||!stripe||!preview)stopWithError("allocation");
  loadSettings();
  if(!panel.begin(40000000))stopWithError("CO5300");
  bus.beginWrite();
  bus.writeC8D8(0x36,0xA0);
  bus.endWrite();
  panel.setBrightness(0);
  initReef();
  beginFrame();if(cfg.scene)fireworks();else aquarium();present();
  panel.setBrightness((cfg.brightness*255+50)/100);
  startNetwork();
}
void loop(){
  static uint32_t last=micros(),report=millis(),frames=0;
  keyScan();
  if(online)web.handleClient();
  usb();persist();
  if(pairing){
    if(millis()-pairingAt>=45000)pairPage(0);
    else {delay(2);return;}
  }
  uint32_t now=micros();
  if(now-last<33333){delay(1);return;}
  dt=clampf((now-last)*.000001f,.001f,.095f)*cfg.speed*.01f;
  last=now;clockSec+=dt;
  beginFrame();
  if(cfg.scene)fireworks();else aquarium();
  present();sampleBed();
  frames++;
  uint32_t elapsed=millis()-report;
  if(elapsed>=3000){
    if(Serial)Serial.printf("HoloTank v3.4 scene=%s flipY=%d flipX=%d fish=%d fps=%.1f AP=%d clients=%d heap=%u psram=%u\n",
      cfg.scene?"fireworks":"reef",cfg.mirror,cfg.flipX,cfg.fish,frames*1000.0f/elapsed,online,WiFi.softAPgetStationNum(),ESP.getFreeHeap(),ESP.getFreePsram());
    report=millis();frames=0;
  }
  delay(1);
}
