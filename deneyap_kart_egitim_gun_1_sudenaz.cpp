// daha fazlası içim --> https://deneyapkart.org/


#define led1 D12 // global değişken 


// --- D12 ye TAKILI TEK LEDİ YAKIP SONDÜRME ---

void setup() { // kurulum kısmıdır, sadece bir kere başta çalışır 
  pinMode(D12, OUTPUT); //pinimizi tanıtalım ve ne yapması gerektiğini söyleyelim (çıkış pini olarak kullanıcak veri göndderilecek)
  }
            
void loop() {
  digitalWrite(D12, HIGH); // d12 pinini aç yani elektrik gönder
  delay(1000); // verilen milisaniye kadar bekle
  digitalWrite(D12, LOW); // d12 pinini kapat eletriği kes
  delay(1000); // yine verilen milisaniye kadar bekleyelim
    } 


// ---D12 ve D13 TAKILI LEDLERİ SIRASI İLE YAKIP SÖNDÜRME---

void setup(){ 
  pinMode(D12, OUTPUT);
  pinMode(D13, OUTPUT);

}

void loop(){
  digitalWrite(D12, HIGH); 
  delay(1000); 
  digitalWrite(D12, LOW); 
  delay(1000);
  digitalWrite(D13, HIGH); 
  delay(1000); 
  digitalWrite(D13, LOW); 
  delay(1000);
}


// ---İKİ LEDİ DE AYNI ANDA AÇIP KAPATMA---
void setup(){ 
  pinMode(D12, OUTPUT);
  pinMode(D13, OUTPUT);

}

void loop(){
  digitalWrite(D12, HIGH); 
  digitalWrite(D13, HIGH); 
  delay(500); 
  digitalWrite(D12, LOW); 
  digitalWrite(D13, LOW); 
  delay(500);
}



// --- ANALOG LED YAKMA ---
void setup(){
  pinMode(led1, OUTPUT);

}

void loop (){
  analogWrite(led1,0); // değer verdiğimi kısım ledmizin parlaklık sevyesni gösteriri
  delay(200);
  analogWrite(led1,100);
  delay(200);
  analogWrite(led1,500);
  delay(200);
}

//--- PARLAKLIĞI GİDEREK ARTTIRMA - for döngüsü ile ---
void setup(){
  pinMode(led1, OUTPUT);

}

void loop (){
  for (int i = 0; i< 255; i++){
  analogWrite(led1,i); // değer verdiğimi kısım ledmizin parlaklık sevyesni gösteriri
  delay(200);
  }
  analogWrite(led1,LOW);
  delay(5000);
}

// --- PARLAKLIĞI GİDEREK AZALTMA - FOR DÖNGÜSÜ İLE ---
void setup(){
  pinMode(led1, OUTPUT);

}

void loop (){
    for (int i = 0; i< 255; i++){
  analogWrite(led1,i); // değer verdiğimi kısım ledmizin parlaklık sevyesni gösteriri
  delay(200);
  }
  analogWrite(led1,LOW);
  delay(500);

  for (int j = 255; j > 0; j--){
  analogWrite(led1,j); // değer verdiğimi kısım ledmizin parlaklık sevyesni gösterir
  delay(200);
  }
  analogWrite(led1,LOW);
  delay(500);
}


// ---PARLAKLIĞI ARTTIRIP AZALTMA FOR İLE ---
void setup(){
  pinMode(led1, OUTPUT);

}

void loop (){
  for (int j = 255; j > 0; j--){
  analogWrite(led1,j); // değer verdiğimi kısım ledmizin parlaklık sevyesni gösterir
  delay(200);
  }
  analogWrite(led1,LOW);
  delay(5000);
}


// --- KART ÜZERİNDEKİ RGB LEDİ YAKMA ---

void setup(){
}

void loop() {

  // Mavi
  neopixelWrite(RGBLED, 0, 0, 64);  // Parlaklık değeri 64 seçilmiştir. 0-255 arası parlaklık değeri verilmektedir.
  delay(200);

  // Yeşil
  neopixelWrite(RGBLED, 0, 64, 0);
  delay(200);

  // Kırmızı
  neopixelWrite(RGBLED, 64, 0, 0);
  delay(200);

  // Beyaz
  neopixelWrite(RGBLED, 64, 64, 64);
  delay(200);

  // Renk Yok
  neopixelWrite(RGBLED, 0, 0, 0);
  delay(200);

  // Cyan
  neopixelWrite(RGBLED, 0, 64, 64);
  delay(200);

  // Meganta
  neopixelWrite(RGBLED, 64, 0, 64);
  delay(200);

  // Sarı
  neopixelWrite(RGBLED, 64, 64, 0);
  delay(200);
}
 
// ya da 
void loop() {
neopixelWrite(RGBLED, 0, 64, 200);
}






















//--- OLASI HATALAR VE ÇÖZÜMLERİ ---

/*kodda hata yok ama hata alıyorsam bu karttaki haberleşmeden kaynaklı olabilr 
kartı çıkaraıp reset butonuna basılı halde usb yi takıp bu şekilde yüklemeyi deneyebliliriz*/

/*Deneyap kart hem veri işler hem de veri yükler bu nedenle kartta değişiklik yapmak yüklemenin deva etmesi demek
bu da kartımızı fazla ısındırabilir ve bri süre sonra yanmasına neden olabilir, 
bunu önlemek için yapılacak şey ilem bitiminde kart bağlantısını kesip kodu öyle yazmak */

