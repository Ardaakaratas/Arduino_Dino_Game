#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int butonPin = 2;
const int buzzerPin = 3;

// LCD 5x8 özel karakter matrisleri
byte dino[8] = {
  B00111, B00101, B00111, B10110,
  B11111, B01110, B01010, B01010
};
byte kucukKaktus[8] = {
  B00000, B00000, B00100, B10101,
  B10101, B11110, B00100, B00100
};
byte ortaKaktus[8] = {
  B00000, B00100, B10100, B10101,
  B11101, B00110, B00100, B00100
};
byte buyukKaktus[8] = {
  B00100, B00101, B10101, B10110,
  B11100, B00100, B00100, B00100
};
byte kus[8] = {
  B00000, B00110, B01111, B11110,
  B00110, B00000, B00000, B00000
};

int dinoSatir = 1;           // 1: yer, 0: hava (zıplama)
int engelSutun = 15;
int engelTuru = 1;           // 1-3: kaktüsler, 4: kuş
int skor = 0;
int oyunHizi = 300;
bool oyunBitti = false;
bool zipladi = false;

unsigned long sonHareketZamani = 0;
unsigned long ziplamaZamani = 0;
const unsigned long ziplamaSuresi = 600;

void baslatSesi() {
  tone(buzzerPin, 523, 100); delay(120);
  tone(buzzerPin, 659, 100); delay(120);
  tone(buzzerPin, 784, 150); delay(160);
}

void ziplamaSesi() {
  tone(buzzerPin, 880, 80);
}

void bitisSesi() {
  tone(buzzerPin, 300, 180); delay(200);
  tone(buzzerPin, 200, 300); delay(320);
}

void oyunuSifirla() {
  dinoSatir = 1;
  engelSutun = 15;
  engelTuru = 1;
  skor = 0;
  oyunHizi = 300;
  oyunBitti = false;
  zipladi = false;
  lcd.clear();
  baslatSesi();
}

void setup() {
  pinMode(butonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.createChar(0, dino);
  lcd.createChar(1, kucukKaktus);
  lcd.createChar(2, ortaKaktus);
  lcd.createChar(3, buyukKaktus);
  lcd.createChar(4, kus);

  lcd.setCursor(3, 0);
  lcd.print("DINO GAME");
  lcd.setCursor(1, 1);
  lcd.print("Butona Basiniz");

  while (digitalRead(butonPin) == HIGH) {
    delay(20);
  }
  delay(200);
  oyunuSifirla();
}

void loop() {
  if (oyunBitti) {
    if (digitalRead(butonPin) == LOW) {
      delay(200);
      oyunuSifirla();
    }
    return;
  }

  unsigned long simdi = millis();

  // Zıplama kontrolü
  if (digitalRead(butonPin) == LOW && !zipladi) {
    zipladi = true;
    dinoSatir = 0;
    ziplamaZamani = simdi;
    ziplamaSesi();
    lcd.setCursor(2, 1);
    lcd.print(" ");
  }

  // Zıplama süresi bitince yere in
  if (zipladi && (simdi - ziplamaZamani >= ziplamaSuresi)) {
    zipladi = false;
    dinoSatir = 1;
    lcd.setCursor(2, 0);
    lcd.print(" ");
  }

  // Dinozoru çiz
  lcd.setCursor(2, dinoSatir);
  lcd.write(byte(0));

  // Engeli kaydır ve çarpışma kontrolü yap
  if (simdi - sonHareketZamani >= (unsigned long)oyunHizi) {
    sonHareketZamani = simdi;

    int engelSatir = (engelTuru == 4) ? 0 : 1;
    lcd.setCursor(engelSutun, engelSatir);
    lcd.print(" ");

    engelSutun--;
    if (engelSutun < 0) {
      engelSutun = 15;
      skor++;
      if (oyunHizi > 120) {
        oyunHizi -= 10; // Seviye ilerledikçe hızlanma
      }
      engelTuru = (skor < 5) ? random(1, 4) : random(1, 5);
    }

    engelSatir = (engelTuru == 4) ? 0 : 1;
    lcd.setCursor(engelSutun, engelSatir);
    lcd.write(byte(engelTuru));

    // Skor göstergesi
    lcd.setCursor(12, 0);
    lcd.print(skor);

    // Çarpışma kontrolü
    if (engelSutun == 2 && engelSatir == dinoSatir) {
      oyunBitti = true;
      bitisSesi();
      lcd.clear();
      lcd.setCursor(3, 0);
      lcd.print("GAME OVER");
      lcd.setCursor(2, 1);
      lcd.print("Skor: ");
      lcd.print(skor);
    }
  }
}
