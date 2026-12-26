# PIC18F45K22 Tabanlı Hız Ölçüm ve Limit Kontrol Sistemi

İki sensör arasındaki geçiş süresine dayalı hız ölçümü, OLED ekran ve kırmızı flaşör. RF/Doppler radar değildir. PCB EasyEDA'da tasarlandı; çalışma breadboard üzerinde deneysel olarak gösterildi. Bilgisayar simülasyonu ve üretilmiş PCB doğrulaması yoktur.

## Yapılandırma
- PIC18F45K22, dahili 8 MHz osilatör, nominal 5 V devre beslemesi
- 50 mm sensör aralığı (kod parametresi), sabit 5 km/sa limit
- Timer1: 4 µs sayaç adımı; Timer2: 1 ms kesme
- Flaşör: 250 ms açık / 250 ms kapalı, 2 Hz, %50 hedef duty
- Breadboard uygulamasında şematikteki reset ve limit butonları ile ayrı yeşil güç LED'i kullanılmadı.

## Dosyalar
- [PCB ve şematik SVG, Gerber, BOM, firmware ZIP](design/)
- [C kaynak kodları](firmware/)
- [Arşivdeki son ana kod belgesi](docs/PIC18F45K22_Son_Kod.docx)
- [Osiloskop ölçüm tablosu](data/oscilloscope-measurements.csv)
- [Orijinal fotoğraflar ve sessiz laboratuvar videosu](assets/)
- [Portföy detay sayfası](../hiz-radari.html)

Osiloskop fotoğrafları 2 Hz, 499,9 ms periyot ve 4,24 Vpp alarm sinyali gösteriyor. Görev çevrimi ekrandaki eşit sürelerden yaklaşık %50 olarak yorumlanmıştır; ham örnek verisi yoktur. Hız ölçüm doğruluğu bağımsız bir referansla kalibre edilmemiştir. PCB Gerber'i üretimden önce DRC ve kontur açısından kontrol edilmelidir; düzenlenebilir EasyEDA JSON kaynağı mevcut pakette yoktur.
