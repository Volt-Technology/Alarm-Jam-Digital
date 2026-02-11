#include <Arduino.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>

#define buzzer 11

char waktu[9];
char angka[15];
bool alarmNyala        = false;
unsigned long mulai;
unsigned long akhirr   = 0;
unsigned long nol      = 0;
unsigned long interval = 10000; // waktu nyala 10 detik
bool tampil            = true;
bool teks              = false;
int terakhir           = -1;

uint8_t detikk = 30; // Ganti detik di sini
uint8_t menitt = 42; // Ganti Menit di sini
uint8_t jamm   = 16; // Ganti Jam   di sini

LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS3231 rtc;

void setup(){
  lcd.backlight();
  lcd.init();
  rtc.begin();
  pinMode(buzzer, OUTPUT);

  if (! rtc.begin()) {
    while (1) delay(10);
  }

  //rtc.adjust(DateTime(tahun, bulan, hari, jam, menit, detik)); -> Manual
  //rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); // -> Setup Awal
  if (rtc.lostPower()) {
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); // -> Otomatis
  }
}

void loop(){
  DateTime now = rtc.now();
  float suhu   = rtc.getTemperature();
  unsigned long milis = millis();

  int detik = now.second();
  int menit = now.minute();
  int jam   = now.hour();
  int hari  = now.day();
  int bulan = now.month();
  int tahun = now.year();

  // agar besok alarm nyala
  if(hari     != terakhir){
    alarmNyala = false;
    terakhir   = hari;
  }

  if(!alarmNyala){
  // Jam
  lcd.setCursor(0, 0);
  lcd.print("JAM > ");
  sprintf(waktu, "%02d:%02d:%02d",
            jam,
            menit,
            detik);
  lcd.print(waktu);
  
  // gantian suhu dan tanggal // 5 Detik
  if(milis - akhirr >= 5000){ 
    akhirr = milis;
    tampil = !tampil;
  }
  //tanggal
  if(tampil){
  lcd.setCursor(0, 1);
  lcd.print("TGL > ");
  sprintf(angka, "%d-%d-%d",
              hari,
              bulan,
              tahun);
  lcd.print(angka);
  }else{
  // suhu
  lcd.setCursor(0, 1);
  lcd.print("TMP > ");
  lcd.print(suhu);
  lcd.print(" C    ");
  }
}
  // alarm
  if(detik  == detikk &&
     menit  == menitt &&
     jam    == jamm   &&
    !alarmNyala){
      alarmNyala = true;
      mulai = millis();
      digitalWrite(buzzer, HIGH);
    }

    // teks kedip
  if(alarmNyala){
    if(milis - nol >= 500){
        nol  = milis;
        teks = !teks;

      if(teks){
        lcd.setCursor(0, 0);
        lcd.print("   PERINGATAN!    ");
        lcd.setCursor(0, 1);
        lcd.print("   ALARM NYALA   ");
      }else{
        lcd.setCursor(0, 1);
        lcd.print("              ");
      
       }
      }
     }

  // alarm nyala selama yang ditentukan interval
  if(alarmNyala && millis() - mulai >= interval){
    alarmNyala = false;
    digitalWrite(buzzer, LOW);
    }
}
