# Arduino 16x2 I2C LCD Dino Oyunu

Arduino Uno, 16x2 I2C LCD ekran, push buton ve buzzer kullanılarak geliştirilmiş gömülü sistem oyun uygulaması. Proje, I2C haberleşme protokolü, LCD üzerinde özel piksel karakter (5x8) tanımlama ve `millis()` tabanlı zamanlama pratiği amacıyla geliştirilmiştir.

## Kullanılan Malzemeler
- Arduino Uno
- 16x2 I2C LCD Ekran (`0x27` adresi)
- 1 adet Push Buton
- 1 adet Buzzer
- Breadboard ve jumper kablolar

## Pin Bağlantıları

**16x2 I2C LCD Ekran**
- **VCC:** 5V
- **GND:** GND
- **SDA:** A4
- **SCL:** A5

**Push Buton**
- **Sinyal:** Dijital Pin 2 (`INPUT_PULLUP`)
- **Diğer Uç:** GND

**Buzzer**
- **Pozitif (+):** Dijital Pin 3
- **Negatif (-):** GND

## Özellikler
- `LiquidCrystal_I2C` ile özel 5x8 karakter matrisleri (dinozor, 3 farklı boyda kaktüs ve kuş)
- `millis()` tabanlı akıcı oyun döngüsü ve çarpışma kontrolü
- Skor takibi ve ilerledikçe artan oyun hızı
- Buzzer ile başlangıç, zıplama ve oyun sonu ses efektleri

## Gerekli Kütüphaneler
- `Wire.h` (Arduino IDE ile yerleşik gelir)
- `LiquidCrystal_I2C.h`

  
## DEMO OYNANIŞ
- https://github.com/user-attachments/assets/739b7f81-23dd-4fed-8ab9-f50fbaf77de9
