#include <IRac.h>
#include <IRmacros.h>
#include <IRrecv.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <IRtext.h>
#include <IRtimer.h>
#include <IRutils.h>
#include <i18n.h>
#include <ir_Airton.h>
#include <ir_Airwell.h>
#include <ir_Amcor.h>
#include <ir_Argo.h>
#include <ir_Bosch.h>
#include <ir_Carrier.h>
#include <ir_Coolix.h>
#include <ir_Corona.h>
#include <ir_Daikin.h>
#include <ir_Delonghi.h>
#include <ir_Ecoclim.h>
#include <ir_Electra.h>
#include <ir_Fujitsu.h>
#include <ir_Goodweather.h>
#include <ir_Gree.h>
#include <ir_Haier.h>
#include <ir_Hitachi.h>
#include <ir_Kelon.h>
#include <ir_Kelvinator.h>
#include <ir_LG.h>
#include <ir_Magiquest.h>
#include <ir_Midea.h>
#include <ir_Mirage.h>
#include <ir_Mitsubishi.h>
#include <ir_MitsubishiHeavy.h>
#include <ir_NEC.h>
#include <ir_Neoclima.h>
#include <ir_Panasonic.h>
#include <ir_Rhoss.h>
#include <ir_Samsung.h>
#include <ir_Sanyo.h>
#include <ir_Sharp.h>
#include <ir_Tcl.h>
#include <ir_Technibel.h>
#include <ir_Teco.h>
#include <ir_Toshiba.h>
#include <ir_Transcold.h>
#include <ir_Trotec.h>
#include <ir_Truma.h>
#include <ir_Vestel.h>
#include <ir_Voltas.h>
#include <ir_Whirlpool.h>
#include <ir_York.h>
 
/* IRremoteESP8266: IRsendDemo - demonstrates sending IR codes with IRsend.
 *
 * Version 1.1 January, 2019
 * Based on Ken Shirriff's IrsendDemo Version 0.1 July, 2009,
 * Copyright 2009 Ken Shirriff, http://arcfn.com
 *
 * An IR LED circuit *MUST* be connected to the ESP8266 on a pin
 * as specified by kIrLed below.
 *
 * TL;DR: The IR LED needs to be driven by a transistor for a good result.
 *
 * Suggested circuit:
 *     https://github.com/crankyoldgit/IRremoteESP8266/wiki#ir-sending
 *
 * Common mistakes & tips:
 *   * Don't just connect the IR LED directly to the pin, it won't
 *     have enough current to drive the IR LED effectively.
 *   * Make sure you have the IR LED polarity correct.
 *     See: https://learn.sparkfun.com/tutorials/polarity/diode-and-led-polarity
 *   * Typical digital camera/phones can be used to see if the IR LED is flashed.
 *     Replace the IR LED with a normal LED if you don't have a digital camera
 *     when debugging.
 *   * Avoid using the following pins unless you really know what you are doing:
 *     * Pin 0/D3: Can interfere with the boot/program mode & support circuits.
 *     * Pin 1/TX/TXD0: Any serial transmissions from the ESP8266 will interfere.
 *     * Pin 3/RX/RXD0: Any serial transmissions to the ESP8266 will interfere.
 *   * ESP-01 modules are tricky. We suggest you use a module with more GPIOs
 *     for your first time. e.g. ESP-12 etc.
 */
 
#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <GyverTimer.h>
long int vkl = 1; // установка времени в часах ТОЛЬКО ЦЕЛЫЕ ЗНАЧЕНИЯ
long int sushka = 4; // eстановка времени сушки в минутах ТОЛЬКО ЦЕЛЫЕ ЗНАЧЕНИЯ
GTimer cooling(MS, vkl*60*60*1000); // 
GTimer drying (MS, sushka*60*1000); // sushka*60*1000
GTimer secCool(MS, 1*60*1000); // 1 Минута ожидания перед повторной отправкой
const uint16_t kIrLed = 12;  // ESP8266 GPIO pin to use. Recommended: 4 (D2).
 
IRsend irsend(kIrLed);  // Set the GPIO to be used to sending the message.
//Mesg Desc.: Model: 1 (YAW1F), Power: Off, Mode: 1 (Cool), Temp: 16C, Fan: 3 (High), Turbo: Off, Econo: Off, IFeel: Off, WiFi: Off, XFan: Off, Light: Off, Sleep: Off, Swing(V) Mode: Manual, Swing(V): 0 (Last), Swing(H): 0 (Off), Timer: Off, Display Temp: 0 (Off)
uint16_t Off[279] = {9100, 4490,  528, 1664,  660, 544,  658, 544,  658, 548,  526, 1664,  528, 1664,  660, 544,  658, 548,  658, 544,  656, 546,  658, 544,  656, 546,  660, 544,  658, 544,  658, 544,  660, 546,  656, 546,  658, 546,  656, 544,  658, 546,  658, 544,  658, 544,  658, 544,  658, 546,  660, 542,  658, 546,  658, 542,  658, 548,  526, 1664,  660, 544,  528, 1664,  660, 548,  658, 546,  524, 1666,  660, 544,  658, 20034,  660, 544,  660, 542,  658, 546,  658, 546,  658, 542,  660, 544,  656, 544,  658, 548,  658, 544,  658, 542,  658, 544,  658, 548,  656, 544,  526, 1666,  660, 544,  658, 548,  658, 544,  658, 544,  658, 544,  656, 550,  656, 544,  660, 544,  656, 544,  658, 548,  658, 544,  658, 542,  658, 544,  656, 548,  526, 1666,  662, 544,  526, 1664,  528, 1668,  658, 40244,  9072, 4488,  530, 1662,  660, 544,  658, 542,  658, 546,  528, 1662,  530, 1662,  662, 542,  660, 544,  658, 544,  658, 542,  658, 544,  658, 548,  658, 544,  658, 544,  658, 544,  658, 546,  660, 542,  660, 542,  660, 544,  660, 544,  660, 542,  660, 542,  658, 544,  656, 546,  660, 542,  660, 542,  660, 540,  658, 548,  526, 1664,  530, 1664,  528, 1662,  660, 548,  658, 544,  528, 1662,  660, 544,  656, 20032,  660, 572,  630, 544,  658, 544,  658, 548,  658, 544,  656, 546,  656, 544,  658, 548,  656, 544,  658, 544,  658, 544,  658, 546,  658, 544,  658, 542,  658, 546,  658, 546,  656, 546,  658, 542,  658, 544,  658, 546,  526, 1664,  528, 1666,  660, 542,  658, 550,  656, 544,  656, 546,  656, 546,  654, 550,  656, 544,  526, 1664,  528, 1664,  528, 1668,  658};  // GREE
 
//Mesg Desc.: Model: 1 (YAW1F), Power: On, Mode: 1 (Cool), Temp: 16C, Fan: 3 (High), Turbo: Off, Econo: Off, IFeel: Off, WiFi: Off, XFan: Off, Light: Off, Sleep: Off, Swing(V) Mode: Manual, Swing(V): 0 (Last), Swing(H): 0 (Off), Timer: Off, Display Temp: 0 (Off)
uint16_t On[279] = {9108, 4488,  530, 1662,  662, 544,  656, 572,  498, 1670,  528, 1662,  530, 1666,  660, 544,  654, 552,  656, 544,  656, 546,  658, 544,  658, 550,  656, 544,  658, 544,  656, 546,  656, 550,  656, 544,  656, 546,  656, 546,  656, 548,  656, 546,  656, 546,  656, 544,  658, 548,  658, 544,  656, 546,  656, 544,  658, 548,  526, 1666,  658, 546,  526, 1666,  658, 548,  658, 544,  526, 1664,  658, 544,  658, 20036,  658, 546,  656, 546,  656, 546,  656, 548,  658, 546,  656, 546,  658, 544,  656, 548,  656, 546,  656, 544,  658, 544,  656, 550,  656, 548,  526, 1664,  660, 546,  656, 548,  656, 546,  656, 546,  656, 544,  658, 546,  656, 546,  656, 544,  660, 544,  656, 548,  656, 546,  656, 546,  656, 544,  658, 548,  524, 1668,  660, 544,  526, 1666,  658, 550,  656, 40252,  9076, 4492,  528, 1662,  660, 544,  658, 544,  526, 1668,  528, 1664,  528, 1664,  660, 544,  658, 548,  660, 542,  658, 544,  658, 544,  658, 548,  658, 544,  658, 544,  660, 542,  658, 548,  658, 544,  658, 546,  656, 544,  658, 548,  658, 546,  654, 544,  658, 544,  658, 548,  658, 542,  658, 544,  658, 544,  656, 548,  526, 1664,  530, 1664,  530, 1664,  660, 548,  656, 546,  524, 1664,  660, 544,  658, 20030,  660, 544,  656, 544,  658, 544,  656, 550,  658, 542,  656, 544,  658, 544,  656, 550,  656, 544,  656, 544,  656, 546,  658, 546,  658, 544,  656, 546,  656, 544,  656, 548,  658, 544,  656, 544,  656, 544,  656, 550,  526, 1664,  526, 1664,  660, 544,  656, 550,  656, 546,  656, 544,  656, 546,  656, 548,  658, 546,  524, 1664,  528, 1666,  658, 550,  654};  // UNKNOWN 3F83873A
 
//Mesg Desc.: Model: 2 (YBOFB), Power: On, Mode: 1 (Cool), Temp: 16C, Fan: 3 (High), Turbo: Off, Econo: Off, IFeel: Off, WiFi: Off, XFan: Off, Light: Off, Sleep: Off, Swing(V) Mode: Manual, Swing(V): 0 (Last), Swing(H): 0 (Off), Timer: Off, Display Temp: 0 (Off)
uint16_t cool16[279] = {9112, 4484,  528, 1662,  660, 572,  628, 546,  524, 1670,  526, 1664,  528, 1666,  660, 544,  658, 548,  656, 546,  656, 546,  656, 546,  654, 550,  658, 546,  656, 544,  658, 544,  658, 548,  656, 546,  658, 544,  656, 544,  658, 548,  658, 546,  656, 546,  658, 542,  656, 550,  658, 544,  656, 546,  656, 544,  658, 550,  526, 1664,  658, 546,  526, 1664,  658, 548,  658, 546,  524, 1668,  656, 546,  658, 20028,  660, 544,  658, 544,  658, 544,  658, 548,  656, 548,  654, 546,  656, 546,  658, 546,  656, 548,  654, 546,  656, 546,  656, 548,  658, 542,  526, 1666,  660, 544,  658, 550,  656, 544,  656, 544,  658, 546,  656, 550,  656, 546,  658, 544,  658, 544,  656, 548,  658, 544,  656, 546,  658, 544,  658, 548,  526, 1664,  658, 544,  524, 1666,  660, 546,  658, 40238,  9076, 4488,  528, 1664,  662, 544,  656, 544,  526, 1668,  530, 1664,  528, 1664,  660, 544,  658, 548,  658, 544,  658, 544,  658, 542,  658, 548,  658, 546,  658, 544,  656, 544,  658, 548,  656, 544,  656, 544,  658, 544,  658, 548,  658, 544,  658, 544,  656, 546,  658, 548,  658, 544,  658, 544,  656, 546,  658, 548,  526, 1662,  530, 1662,  528, 1664,  660, 548,  658, 544,  526, 1664,  660, 544,  658, 20030,  660, 544,  658, 544,  658, 546,  658, 548,  658, 544,  658, 544,  658, 544,  658, 548,  656, 544,  658, 544,  658, 546,  658, 546,  658, 544,  658, 546,  658, 544,  658, 548,  656, 544,  660, 544,  656, 548,  658, 548,  526, 1664,  526, 1666,  658, 544,  658, 550,  656, 546,  656, 544,  654, 548,  658, 548,  658, 546,  524, 1666,  528, 1664,  658, 550,  658};  // GREE
 
//Mesg Desc.: Model: 2 (YBOFB), Power: On, Mode: 2 (Fan), Temp: 26C, Fan: 0 (Auto), Turbo: Off, Econo: Off, IFeel: Off, WiFi: Off, XFan: Off, Light: Off, Sleep: Off, Swing(V) Mode: Manual, Swing(V): 0 (Last), Swing(H): 0 (Off), Timer: Off, Display Temp: 0 (Off)
uint16_t fan26[279] = {9104, 4482,  532, 1660,  530, 1662,  660, 572,  498, 1668,  526, 1666,  526, 1666,  658, 546,  656, 548,  656, 546,  526, 1664,  658, 546,  524, 1670,  660, 544,  658, 544,  656, 544,  658, 550,  656, 544,  656, 546,  654, 548,  654, 550,  658, 544,  656, 546,  656, 544,  656, 550,  656, 544,  658, 544,  660, 542,  656, 548,  526, 1664,  660, 544,  526, 1664,  660, 548,  656, 546,  524, 1666,  658, 544,  656, 20028,  658, 546,  656, 546,  658, 544,  656, 548,  656, 544,  656, 546,  656, 544,  656, 548,  658, 544,  656, 546,  656, 546,  654, 550,  656, 546,  524, 1666,  656, 546,  656, 550,  658, 544,  656, 544,  658, 544,  658, 546,  658, 546,  656, 542,  658, 544,  656, 548,  656, 546,  656, 544,  656, 544,  660, 546,  524, 1666,  658, 544,  658, 546,  654, 550,  656, 40228,  9074, 4488,  528, 1664,  528, 1664,  660, 544,  528, 1666,  530, 1662,  528, 1664,  660, 544,  658, 546,  658, 542,  526, 1662,  660, 544,  526, 1668,  658, 544,  658, 542,  658, 544,  656, 548,  656, 544,  658, 544,  658, 544,  656, 548,  658, 544,  656, 544,  656, 546,  656, 546,  658, 542,  658, 544,  658, 542,  660, 546,  528, 1662,  528, 1662,  530, 1664,  658, 548,  658, 544,  526, 1662,  660, 544,  658, 20022,  660, 544,  656, 544,  658, 544,  656, 548,  656, 544,  658, 544,  658, 544,  658, 548,  656, 546,  654, 544,  656, 546,  656, 548,  656, 546,  656, 546,  658, 542,  658, 548,  656, 544,  658, 544,  656, 544,  658, 548,  524, 1664,  530, 1664,  658, 546,  654, 550,  656, 546,  658, 544,  656, 544,  656, 550,  656, 546,  524, 1664,  658, 544,  656, 548,  656};
long int blinktmr = 0;
byte blinkFlag = 0;
 
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  irsend.begin();
  Serial.begin(115200);
  Serial.println("Starting after reboot ");
  delay(10000);
  Serial.println("Sending On command to split");
  irsend.sendRaw(On, 279, 38);
  delay(10000);
  Serial.println("Sending cool16 command to split ");
  irsend.sendRaw(cool16, 279, 38);
  delay(10000);
}
 
void loop() {
 
  if (cooling.isReady()){
    irsend.sendRaw(fan26, 279, 38);
    drying.start();
    //Serial.print("drying");
    while (!drying.isReady()){
      Serial.print(".");
 
    }
    //Serial.println();
    irsend.sendRaw(cool16, 279, 38);
 
    secCool.start();
    while (!secCool.isReady()){
      Serial.print("*");
    }
 
    irsend.sendRaw(cool16, 279, 38);
 
 
    //Serial.println("cooling");
  }
 
  if (millis()-blinktmr > 500){
    digitalWrite(LED_BUILTIN, !blinkFlag);
    blinkFlag = !blinkFlag;
    blinktmr = millis();
  }
 
}
