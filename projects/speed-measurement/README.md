# PIC18F45K22 tabanlı hız ölçüm ve limit kontrol sistemi
İki aktif LOW dijital sensör arasındaki zaman farkıyla hız ölçümü; OLED ve kırmızı flaşör. RF/Doppler radar değildir.

## Sürümler / doğrulama
| Özellik | V1.0 (breadboard) | V1.1 (Proteus) |
|---|---|---|
| Sensör mesafesi, saat | 50 mm; 8 MHz | 50 mm; 8 MHz |
| Limit | Sabit 5 km/sa | Açılış 5; RA0/RA1 ile 1–30 km/sa |
| Donanım | Reset/limit butonları ve ayrı yeşil LED kullanılmadı | Şematikteki kontrol elemanları ve yeşil güç LED'i |
| Yazılım | Arşivlenen fiziksel prototip kodu | Kenar zaman damgası, kısa darbe filtreleme, 10 s timeout/blokaj, 30 ms yeniden hazır olma, debounce, I²C hata yönetimi, WDT/BOR |
| Doğrulama | Breadboard ve osiloskop 2 Hz, 499,9 ms, 4,24 Vpp; yaklaşık %50 | XC8 2.46 başarılı derleme, Proteus manuel testlerinde flaşör yaklaşık 2 Hz, 500 ms, %50; limit değiştirme, reset, ters yön, zaman aşımı, sensör blokajı |
| Eksik doğrulama | Kalibre edilmiş hız referansı, üretilmiş PCB | Hassas hız kalibrasyonu, fiziksel uygulama, WDT/BOR ve diğer ayrıntılı arıza testleri |

V1.0 ana kod arşivdeki DOCX'ten çıkartıldı; OLED sürücüsü önceki kütüphaneli ZIP'ten alındı. Ana kodun önceki sürümden farkı mesafe 200 → 50 mm ve limit 10 → 5 km/sa sabitleridir. Bu yeniden birleştirilen V1.0 kaynakları paketleme sırasında derlenmedi.

V1.1 kaynakları kullanıcının başarılı MPLAB derlemesinden alınmış ve HEX korunmuştur. MPLAB X 6.20, XC8 2.46, PIC18F-K_DFP 1.13.292; geliştirme dosyalarından gereksiz ara çıktılar ve yerel IDE konfigürasyonları ayıklandı. Proteus dosyası değiştirilmedi. PIC Program File yolunu indirilen HEX'e yeniden yönlendirmek gerekir. Test görüntüleri kullanıcı tarafından simülasyonda alınmıştır; manuel tetikleme süreleri kalibre edilmedi.
  
## Dosyalar
- [V1.0 arşiv kaynakları](firmware/) · [Firmware ZIP](design/PIC18F45K22-firmware.zip)
- [V1.1 MPLAB projesi ve HEX](firmware-v1.1/yeniradarpic18sim.X/)
- [Proteus projesi / kullanım](simulation/)
- [V1.1 MPLAB + Proteus ZIP](design/PIC18F45K22-V1.1-MPLAB-Proteus.zip)
- [Fonksiyon testi sonuçları](data/proteus-functional-results.csv) · [V1.0 ölçümleri](data/oscilloscope-measurements.csv)
- [PCB / şematik SVG, Gerber, BOM](design/) · [Görseller ve video](assets/)
- [Portföy detay sayfası](../hiz-radari.html)

EasyEDA düzenlenebilir kaynak dosyaları sağlanmadı. Gerber ve PCB üretim öncesi DRC ile kontrol edilmelidir. V1.1 için fiziksel doğrulama beklemektedir; güvenlik özellikleri tek tek doğrulanmış bir ürün iddiası değildir.
