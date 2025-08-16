// daha fazlası içim --> https://deneyapkart.org/


// --- POTANSİYOMETRE ÇALIŞTIRMA VE DEĞER OKUMA ---
#define pot A0
void setup() {
    Serial.begin(115200); // SERİ MONUTOR BAŞLANGICI (seri dinleme kısmından görebiliriz çevirdikçe gelen değerle)
    pinMode(pot, INPUT);   // PİN TANIMLADIK
  }
            
void loop() {
    int deger = analogRead(pot); // potansiyometreyi oku ve değişkene yaz
  Serial.println(deger);
    delay(300);
  }


// ===========================================================================================================
//                                            ---NOTLAR---
// potansiyometre  bir ucu gnd bir ucu 3v3 e bağlanır orta bacaktan ise sinyal alınıp analog olarak okunur
// 0 - 4095 arası değer üretir
// potansiyometre ses seviyesi  ayarlamakdan led parlaklığı ayarlamaya kadar geniş kullanım alanına sahiptir.
// ===========================================================================================================


//--- SERVO MOTOR ÖRNEĞİ ---

#include <Deneyap_Servo.h>      // Deneyap Servo kütüphanesi eklenmesi
Servo myservo;                  // Servo için class tanımlanması

void setup() {  
  myservo.attach(D0);           
  // Servo motorun D9 pinine bağlanması  
  // attach(pin, channel=0, freq=50, resolution=12) olarak belirlenmiştir. Kullandığınız motora göre değiştirebilirsiniz
}

void loop() { 
  myservo.write(0);            // Servo motorun milinin döneceği dereceyi belirliyoruz
  delay(500);  
  myservo.write(45); 
  delay(500);
  myservo.write(90);           
  delay(500); 
  myservo.write(135);            
  delay(500); 
  myservo.write(180); 
  delay(500); 
}


// ===========================================================================================================
//                                            ---NOTLAR---
// servo motor (ör: araba bariyeri, kapı açma, dolap kitleme)
// kahverengi gnd, kırmızı 5v, turuncu d0 a balanmalı 
// SERVO MOTORLARLA TAŞ KAĞIT MAKAS OYNAYAN ROBOTLAR TASARLAYABİLİRİZ 
// ===========================================================================================================




// --- SERVO MOTOR DÖNDÜRME ÖRNEĞİ ---

#define pot A0
#include <Deneyap_Servo.h>  // Deneyap Servo kütüphanesi eklenmesi
Servo myservo;  // Servo için class tanımlanması

void setup() {
  myservo.attach(D0);  // Servo motorun D0 pinine bağlanması   

}

void loop() {
  for (int pos = 0; pos <= 180; pos += 15) {  // 0'dan 180 dereceye 15 derece ile gitmesi
    myservo.write(pos);                   // servo motor milinin pos değerindeki dereceye gitmesi
    delay(1000);
  }
  for (int pos = 180; pos >= 0; pos -= 15) {  // 180'dan 0 dereceye 15 derece ile gitmesi
    myservo.write(pos);                   // servo motor milinin pos değerindeki dereceye gitmesi
    delay(1000);
  }
}



// --- SERVO MOTORU POTANSİYOMETRE İLE MANUEL KONTROL ETME ---

#define pot A0  // potansiyometre tanımladık
#include <Deneyap_Servo.h>  // Deneyap Servo kütüphanesi eklenmesi

Servo myservo;  // Servo için class tanımlanması

void setup() {
  myservo.attach(D0); // servo d0 a bağlı
  pinMode(pot, INPUT);
}

void loop() {
  int deger = analogRead(pot);
  int aci = map(deger, 0, 4095,0,180);
  myservo.write(aci);
  delay(100);
}

// ÖNEMLİ  NOT --- projede çoklu servo kullanıyorsak kanal ayarlanması gerekir. Her servoya ayrı kanallar atanır






// --- UZAKTAN LED KONTROLÜ

// NASIL YAPILIR???
/*
 *   Bu örnekte bilgisayarınız veya telefonunuzun WiFi ayarlarından DeneyapKart bağlanılması ve "dydkmpv10" şifresini girilmesi gerekmektedir. 
 *   Daha sonra tarayıcıdan "192.168.4.1" bu adrese girilmesi gerekmektedir. 
 *   Açılan ekrandaki butonlar ile Deneyap Kartlardaki dahili led yanıp ve söndürme işlemlerinin kontrolü sağlanmaktadır.
*/


#include <WiFi.h>
#include <WiFiClient.h>
#include <WiFiAP.h>

const char *ssid = "SudenazDeneyapKart";    // DeneyapKart Erisim Noktasi (AP) ismi
const char *password = "sudenaz44";  // DeneyapKart Erisim Noktasi (AP) sifresi

WiFiServer server(80);  // WiFi sunucusu icin class tanimlama

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);     // Dahili mavi led cikis olarak ayarlandi
  digitalWrite(LED_BUILTIN, HIGH);  // Ledin ilk durumu ayarlandi

  Serial.begin(115200);  // Seri haberlesme baslatildi
  Serial.println();
  Serial.println("Erisim Noktasi (AP) konfigure ediliyor...");

  WiFi.softAP(ssid, password);  // Cihaz Erisim Noktasi (AP) olarak baslatildi
  IPAddress myIP = WiFi.softAPIP();
  Serial.print("Erisim noktasi IP adresi: ");  // Baglanti IP adresi seri port ekrane yazdiriliyor
  Serial.println(myIP);
  server.begin();
  Serial.println("Server baslatildi");
}

void loop() {
  WiFiClient client = server.available();  // Baglanti talepleri dinleniyor

  if (client) {  // Istemci varligi kontrol ediliyor
    Serial.println("Yeni istemci talebi geldi.");
    String currentLine = "";  // Istemciden gelen veriyi tutmak icin String degiskeni tanimlaniyor
    while (client.connected()) {
      if (client.available()) {                        // Istemciden veri kontrolu yapiliyor
        char c = client.read();                        // Veri okunuyor
        Serial.write(c);                               // seri port ekrane veri yaz
        if (c == '\n') {                               // "Yeni Satir" karakteri geldi mi
          if (currentLine.length() == 0) {             // Satirda bulunan veri sayisi sifir mi (istemci talepte bulunmus)
            client.println("HTTP/1.1 200 OK");         // Yanit kodu (e.g. HTTP/1.1 200 OK)
            client.println("Content-type:text/html");  // Istemciye icerik turu ile ilgili bilgi gonderiliyor
            client.println();
            client.print("Ledi <a href=\"/H\">SONDUR</a> <br>");     // Icerik gonderiliyor
            client.print("Ledi <a href=\"/L\">YAK</a> <br>");  // Icerik gonderiliyor
            client.println();                                     //
            break;
          } else {  // Satirdaki veri sayisi sifir degilse, satir temizleniyor
            currentLine = "";
          }
        } else if (c != '\r') {  // Veri "Satir Basi" harici baska bir karakter mi
          currentLine += c;      // Gelen veriyi satir sonuna ekle
        }
        if (currentLine.endsWith("GET /H")) {  // Istemciden gelen talebi kontrol et, "GET /H" ya da "GET /L":
          digitalWrite(LED_BUILTIN, LOW);             // GET /H ledi yakar
        }
        if (currentLine.endsWith("GET /L")) {
          digitalWrite(LED_BUILTIN, HIGH);  // GET /L ledi sondurur
        }
      }
    }
    client.stop();  // Yanittan sonra http baglantisi durdurulur ve yeni istemci talebi beklenir
    Serial.println("Client Disconnected.");
  }
}

// ===========================================================================================================
//                                            ---NOTLAR---
// DENEYAP KARTLAR BİRBİRLERİNE DE BAĞLANABİLİR
// AKILLI EV SİSTEMİ YAPILABİLİR - KAPALI SİSTEM ÇALIŞIR 
//(Uzatan bağlatı için başka methodlar da kullanmamız gerekir yani 2 yönlü bağlatı)
// ===========================================================================================================



// --- LCD EKRAN KULLANIMI (LCD_I2C) ----

/*
 *  ==============================================================================
 *    Bu uygulama örneği için "LiquidCrystal_I2C by Frank de Brabander" kütüphanesi indirilmelidir.  ->https://github.com/johnrickman/LiquidCrystal_I2C<-
 *    Bu uygulama örneği LiquidCrystal_I2C kütüphanesi 1.1.4 versiyonu ile yazılmıştır.
 *  ==============================================================================
*/
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  // 0x27:I2C adresi, 16:karakter sayısı, 2:satır sayısı

void setup() {
  lcd.init();  // LCD'yi başlat
  lcd.backlight();
  lcd.setCursor(0, 0); // kaçıncıdan başlayop kaçıncıda bitsin
  lcd.print("Sudenaz Kalaycik");
  lcd.setCursor(0, 1);
  lcd.print("Deneyap Malatya");
}

void loop() {
}


