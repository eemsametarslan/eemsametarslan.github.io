# PIC18F45K22 V1.1 — Proteus test planı

Durum: XC8 derlemesi başarılı; Proteus'ta manuel fonksiyon testleri gerçekleştirildi. Gözlenen sonuçlar proje data/proteus-functional-results.csv dosyasındadır. Kontrol edilen süreye dayalı hız doğrulaması ve diğer ayrıntılı senaryolar plan olarak kalmıştır; tablodaki ideal sayılar ölçüm değildir.

## 1. Proteus devresi

PIC18F45K22 VSM modelinin kurulu Proteus sürümünde bulunduğunu doğrula. Yoksa başka bir PIC'i aynı yazılımla doğrudan kullanma. Önce MPLAB X'te firmware V1.1'i derle; oluşan .hex'i MCU'nun Program File alanına ata. Sistem saati 8 MHz; kod dahili osilatörü 8 MHz'e ayarlar.

| Bağlantı | Pin (DIP-40) | Bağlantı detayı |
|---|---|---|
| VDD | 11, 32 | +5 V |
| VSS | 12, 31 | GND |
| MCLR / SW1 | 1 | 10 kΩ ile +5 V, reset butonu GND'ye |
| Limit artır / SW2 | 2 / RA0 | 10 kΩ ile +5 V, buton GND'ye |
| Limit azalt / SW3 | 3 / RA1 | 10 kΩ ile +5 V, buton GND'ye |
| Güç göstergesi | MCU bağımsız | +5 V → 1 kΩ → yeşil LED → GND |
| Sensör 1 | 33 / RB0 | Aktif LOW dijital test darbesi |
| Sensör 2 | 34 / RB1 | Aktif LOW dijital test darbesi |
| Flaşör | 17 / RC2 | 330 Ω + kırmızı LED → GND, osiloskop |
| I²C SCL | 18 / RC3 | 4.7 kΩ pull-up |
| I²C SDA | 23 / RC4 | 4.7 kΩ pull-up |

Şematikteki 100 nF besleme bypass kapasitörlerini ve 47 µF giriş kapasitesini koru. Proteus kütüphanende uyumlu SSD1306 I²C OLED modeli varsa, 0x3C adresinde ve modelin gerektirdiği besleme/pull-up geriliminde RC3/RC4'e bağla. OLED modelin yoksa bu ilk testte takmadan devam et; firmware NACK durumunda tekrar denemeli ve RC2 ölçülebilmelidir. Bu durumda OLED ekran ve I²C iyileştirmesi doğrulanmış sayılmaz. Gerçek devrede OLED modülünün lojik gerilim uyumluluğunu kontrol et.

## 2. Sensörlerin dijital olarak modellenmesi

Gerçek TCRT5000 sensörleri yerine iki bağımsız 0/5 V darbe kaynağı (dijital pattern/pulse kaynağı) kullan. Her ikisi başlangıçta HIGH, algılama sırasında LOW. Tek geçişte her LOW darbesini 5 ms yap; açılıştan sonra ilk darbenin öncesinde en az 500 ms bekle. Kaynakları aynı zemine bağla. Her deneyde sensörler arasındaki LOW başlangıcı farkını ayarla. Gerekirse her test için simülasyonu yeniden başlat. Aşağıdaki sabit eşik deneylerinde varsayılan 5 km/sa limitini değiştirme.

Kullanılabilir osiloskop kanallarında CH1 RB0, CH2 RB1, CH3 RC2 (ya da ikinci osiloskop/logic analyzer) ölç. Birinci ve ikinci sensör düşen kenarları arasındaki farkı ölç. Ölçülen hız için v = 180 / Δt(ms) km/sa.

| Senaryo | Sensör 1 düşen kenar | Sensör 2 düşen kenar | Teorik hız | Beklenen |
|---|---:|---:|---:|---|
| Limit altında | 500 ms | 560 ms | 3.0 km/sa | RC2 LOW |
| Eşiğe yakın alt | 500 ms | 545 ms | 4.0 km/sa | RC2 LOW |
| Tam eşik* | 500 ms | 536 ms | 5.0 km/sa | İdeal sayaçta RC2 LOW |
| Eşiğin üstü | 500 ms | 530 ms | 6.0 km/sa | 2 Hz flaşör |
| Üst hız | 500 ms | 518 ms | 10.0 km/sa | 2 Hz flaşör |
| Ters yönde | 560 ms | 500 ms | — | TERS YON, RC2 LOW |
| Eşzamanlı | 500 ms | 500 ms | — | Geçersiz, RC2 LOW |
| Sahte kısa darbe | 500 ms, 0.1 ms LOW | yok | — | Alarm yok, geçerli hız yok |
| Sensör 2 yok | 500 ms | yok | — | Yaklaşık 10 s sonra ZAMAN ASIMI |
| Sensör bloke | 500 ms'den 12 s sonrasına kadar LOW | yok | — | SENSOR BLOKE; HIGH olduktan 30 ms sonra hazır |
| OLED bağlantı hatası | 500 ms | 518 ms | 10.0 km/sa | OLED bağlantısı yokken RC2 flaşör çalışmalı |
| Alarm temizleme | ilk geçiş 18 ms, sonra iki sensör HIGH >30 ms; ikinci geçiş 60 ms | — | 10.0 → 3.0 km/sa | İlk geçişte alarm ON, ikinci geçişte OFF |

* 36 ms eşiğinde gerçek PIC kesme gecikmeleri ve zamanlama çözünürlüğü nedeniyle sınır civarında hassasiyet değişebilir. Tam eşik hesaplaması host testinde sınanmıştır; Proteus ölçümünde ayrı kaydet.

## 3. Buton deneyleri

SW2 (RA0) ve SW3 (RA1) boşta 5 V, basıldığında 0 V. Buton basma ve bırakma sürelerinin her biri en az 25 ms olmalı. Başlangıçta OLED limit 5 km/sa göstermeli.

| Senaryo | Beklenen |
|---|---|
| SW2'ye bir kez bas | Limit 6 km/sa |
| SW3'e bir kez bas | Limit tekrar 5 km/sa |
| SW2'yi 1 s basılı tut | Yalnız 1 km/sa artış |
| İki butona aynı anda bas | Limit değişmez |
| Arka arkaya artır ve azalt | 1–30 km/sa aralığında kalır |
| 6 km/sa hız ölç, limiti 5'ten 6'ya yükselt | Önce flaşör açık, ideal eşikte kapanır |
| SW1'e bas (MCLR) | Reset; varsayılan limit yeniden 5 km/sa |

Eşik hassasiyetinden bağımsız ek test: 10 km/sa ölçüm oluştur, limiti 11 km/sa yap; flaşör kapanmalı. Limiti 9 km/sa'ya indir; tekrar yanıp sönmeli.

## 4. Flaşör ölçümü

Alarm etkin olduğunda RC2 iki periyot gösterilene kadar çalıştır. 100 ms/div ve uygun gerilim ölçeğiyle T ≈500 ms, HIGH ≈250 ms, LOW ≈250 ms, f ≈2 Hz ve duty ≈%50 beklenir. Bunlar V1.1 için beklenen değerlerdir; V1.0 fiziksel ölçümündeki 499.9 ms ve 4.24 Vpp değerlerini V1.1 sonucu olarak kullanma.

## 5. WDT/BOR ve I²C kontrolü

Proteus modelinin WDT ve BOR konfigürasyon bitlerini gerçekten modelleyip modellemediğini kontrol et. Normal kullanımında V1.1 ana döngüsünün sürekli resetlenmediğini izle. WDT testi için yalnız ayrı geçici test derlemesinde ana döngüde WDT beslemesini keserek reset gözlemle; bu test değişikliğini yayınlanan kaynak koda katma. BOR için simülasyon veya akım sınırlı laboratuvar beslemesi kullanarak kontrollü gerilim düşüşünü doğrula; besleme düşürme işlemi OLED ve sensöre zarar verecek şekilde ters gerilim uygulamak anlamına gelmez. I²C modeli uygunsa OLED bağlantısını simülasyonda en az 1 s kes, sonra geri bağla; yeniden başlatma ve hız gösteriminin geri geldiğini gözlemle. WDT/BOR simülasyonda desteklenmiyorsa bunları donanım testine bırak.

## 6. Sonuçların arşivlenmesi

Her deney için ekran görüntüsü, gerçek ölçülen Δt/hız, LED durumu ve ölçülen periyot kaydedilecek. tests/proteus-test-results.csv dosyasındaki boş ölçüm alanlarını doldur, gerçek duruma göre PASS/FAIL işaretle. Proje sayfasında V1.1'in durumunu ancak gerçekleştirdiğimiz testleri ve sınırlamalarını belirterek güncelle.
