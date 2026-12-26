# PIC18F45K22 – Firmware V1.1 (Proteus fonksiyon testi)

V1.0 (breadboard) arşivinin yerine geçmez. Bu paket orijinal şematikteki butonlu tam donanım sürümü için Proteus fonksiyon testinde kullanılan sürümdür. Sensör aralığı 50 mm, açılış limiti 5 km/sa; RA0 ve RA1 butonlarıyla 1–30 km/sa arasında ayarlanır. Ayrı yeşil LED doğrudan 5 V besleme göstergesidir.

## Sürüm değişiklikleri

- Timer1 4 µs adımlı serbest sayaç; iki düşen kenarın zaman farkı, taşmalar dahil alınır. 32 bit zaman damgası taşması dahil modüler fark kullanılır.
- İki ardışık 1 ms örnekte aktif LOW doğrulaması; hesaplamada doğrulama sonu değil ilk kenarlar kullanılır. Çok kısa darbe ve aynı anda/ters sırada gelen tetiklemeler reddedilir. Örnekleme filtrelemesi kısa gerçek darbeleri de reddedebilir; en yüksek kullanılabilir hız gerçek sensör geometrisiyle doğrulanmalıdır.
- İkinci sensör için 10 s zaman aşımı; bir sensörün 10 s boyunca aktif kalması durumunda SENSOR BLOKE. İki sensör tekrar 30 ms pasif kalınca yeniden ölçüme hazır.
- Geçersiz sonuçta uyarı söner. Geçerli limit aşımında 2 Hz, %50 flaşör; yeni bir geçerli/hatalı sonuç veya bloke durumu gelene kadar son alarm korunur (otomatik alarm bitiş süresi eklenmedi).
- OLED: I²C NACK, bekleme zaman aşımı ve yazma/hat çakışması kontrolü. Hata halinde MSSP sıfırlanır; yaklaşık 500 ms aralıkla OLED yeniden başlatılır. 1 s periyodik ekran yazımı ile boşta da hata yakalama amaçlanır. Fiziksel olarak SDA/SCL'yi sürekli LOW tutan bir arızanın düzeltileceği garanti edilmez. Ayrılma ve tekrar takma arası çok kısa ise algılanmayabilir.
- WDTEN ON, WDTPS 1024: nominal 4.096 s, süre hassas değildir. WDT yalnızca ana döngüde Timer2 ilerlediğinde beslenir. BOR nominal 2.85 V (MCU iç reseti; 5 V modüllerin geçerli çalışma sınırını garanti etmez), PWRTEN ve STVREN açık.
- RA0 (LIMIT+) ve RA1 (LIMIT−), 10 kΩ harici pull-up ve GND'ye basan aktif LOW buton girişleri. 25 ms debounce, her basışta 1 km/sa değişim, basılı tutmada tekrar yok. İki buton birlikte basılırsa işlem yapılmaz. Geçerli son ölçüm yeni limitle hemen karşılaştırılır, alarm ve OLED güncellenir. Reset sonrası limit 5 km/sa; EEPROM kaydı yoktur. MCLR (SW1) 10 kΩ pull-up ile VDD'ye, butonla GND'ye bağlanır.

## MPLAB X / XC8

PIC18F45K22 için ayrı bir Standalone Project oluştur. Source Files: main.c, radar_logic.c, oled.c. Header Files: radar_logic.h, oled.h. tests/ klasöründeki dosyalar bilgisayardaki mantık testi için; MPLAB projesine eklenmez. Clean and Build ile HEX üret. Kodun V1.0 kütüphanesiyle karışmamasına dikkat et; V1.1 kendi oled.h ve oled.c dosyalarını kullanır.

## Doğrulama durumu

- Portable radar_logic.c: GCC ile C99, -Wall -Wextra -Werror -pedantic ve undefined behavior sanitizer kullanılarak 17 test grubu çalıştırıldı. Sonuç: tests/host-test-results.txt.
- Bu testler ölçüm algoritmasını ve durum makinesini sınar; PIC register davranışını, interrupt gecikmesini, I²C sinyalini veya gerçek sensör doğruluğunu modellemez.
- PIC XC8 2.46 derlemesi başarılı (PIC18F-K_DFP 1.13.292). Kullanılan HEX dist/default/production altındadır. Proteus manuel fonksiyon testleri gerçekleştirildi: limit aşımı ve yeni limite göre uyarının sonlanması, reset, ters yön, zaman aşımı ve bloke sensör. Zaman kontrollü hassas ölçümler, fiziksel V1.1 testi, WDT/BOR/I²C arıza senaryoları doğrulanmadı. Ayrıntılı test planı PROTEUS_TEST_PLANI.md.
- Referans: [Microchip PIC18(L)F2X/4XK22 datasheet DS40001412G](https://ww1.microchip.com/downloads/en/DeviceDoc/40001412G.pdf), bölümler 4, 12, 13, 15 ve 24.

## Yeniden açma
MPLAB X içinde Open Project ile .X klasörünü seç. Bilgisayara özel/private dosyalar ve ara derleme çıktıları ayıklandı; IDE seçili XC8 ve DFP ile makefile yerel ayarlarını yeniden üretmelidir. Gerekirse Project Properties içinden XC8 2.46 ve PIC18F-K_DFP 1.13.292 seç. Bu temiz kopya yeniden derlenmedi; gönderilen başarılı derleme HEX dosyası değiştirilmeden saklandı.
