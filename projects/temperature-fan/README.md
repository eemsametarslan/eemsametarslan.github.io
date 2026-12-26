# Sıcaklık Kontrollü Fan ve Alarm Devresi

## Tasarım
12 V nominal beslemeli analog sıcaklık kontrolü: 4.7 kΩ dirençler ve NTC ile algılama, 10 kΩ potansiyometre ile referans ayarı; LM358'in iki kanalı karşılaştırıcı olarak kullanılır. R8 = 330 kΩ pozitif geri besleme, IRL540N düşük taraf MOSFET sürücüsü, 220 Ω gate direnci, 100 kΩ pull-down, 1N4001 ters EMK sınırlama diyodu. Fan, buzzer, kırmızı LED alarm çıkışlarıdır; yeşil LED ikinci karşılaştırıcıya bağlıdır. Bu devrede normal ve alarm olmak üzere iki ana çalışma durumu vardır; yeşil gösterge histerezis düğümünü ters karşılaştırdığı için gerçek geçişler karşılaştırıcıların toleranslarıyla değişebilir.

## Tasarım / prototip ayrımı
| | EasyEDA / Proteus | Fiziksel prototip |
|---|---|---|
| Besleme | 12 V nominal | 9 V ve 12 V, çalıştığı proje sahibi tarafından bildirildi |
| NTC | 10 kΩ @25 °C, Proteus B=3900 K | 20 kΩ; beta ve tam bileşen kodu bilinmiyor |
| Sürücü | Proteus IRL540NS modeli / EasyEDA IRL540N | PCB tasarımına göre IRL540N; bileşen üzerindeki kod ölçümle doğrulanmadı |
| PCB | Yaklaşık 80 × 80 mm (Gerber konturu) | Elle üretilmiş ve montajlı; jumper kablosu fotoğrafta görülebilir |
| Test | Kullanıcının simülasyon kaydı | 9 V / 12 V işlev testi (kullanıcı beyanı); fotoğraf, fakat çalışma videosu/ölçüm tablosu yok |

## Gözlenen simülasyon
- 30 °C: motor 0.00 kRPM, yeşil LED etkin, kırmızı LED pasif (orijinal videonun 48. saniyesi).
- 33 °C: motor dönüyor, kırmızı LED etkin, yeşil LED pasif (92. saniye). Potansiyometre ayarlandığından iki gözlem aynı sabit referans altında alınmış kesin açma/kapama sıcaklığı değildir.
- Portföy videosu 18–97 s aralığından alınarak kişisel masaüstü/başlık kısmı kırpılmış, ses kaldırılmış, web uyumlu MP4'e dönüştürülmüştür. Buzzer sesi doğrulanmamıştır.
- Modelin yeni baştan çalıştırılması bu paketleme sırasında yapılmadı.

## Analiz
Geri besleme ihmal edildiğinde V_NTC = VCC × 4700/(4700 + R_NTC + 4700). Potansiyometre uç gerilimi ideal 0–VCC/2.
Beta modeli R(T) = R25 exp[B(1/T_K − 1/298.15)]. Fiziksel NTC için B bilinmediğinden 20 kΩ grafiğinde yalnızca karşılaştırma için 3900 K varsayılmıştır. Çıkış geri beslemesiyle eşik KCL denklemi: (VCC−Vref)/(R1+R_NTC) = Vref/R2 + (Vref−Vo)/R8. İdeal Vo=0/VCC varsayımıyla açma-kapama sıcaklıkları farklıdır. Gerçek LM358 çıkışı raylara ulaşmayabilir; kalibrasyon yapılmadan kesin sıcaklık, histerezis genişliği, fan akımı ve verim iddiası yoktur.

## Dosyalar
- [Şematik SVG](design/Schematic.svg), [PCB SVG](design/PCB.svg), [BOM](design/BOM.csv), [Gerber ve delik dosyaları](design/Gerber.zip)
- [Proteus projesi](simulation/Temperature-Fan-Alarm.pdsprj) (Proteus sürümü ve model kütüphaneleri gerekli)
- [Teorik bölücü verisi](data/ideal-divider.csv), [Gözlemler](data/validation.csv)
- [Proje sayfası](../fan-kontrol.html)

Gerber konturu yaklaşık 80 × 80 mm'dir. PCB yerleşiminde gösterilen açık bağlantı, fotoğrafta jumper kullanımıyla uyumludur; Gerber otomatik üretim öncesi bağlantılar/DRC ve montaj yöntemi kontrol edilmelidir. EasyEDA düzenlenebilir kaynak dosyası ve DRC raporu sağlanmadı.
 
Referans: [TI LM358 veri sayfası](https://www.ti.com/lit/ds/symlink/lm358.pdf), [Infineon IRL540N veri sayfası](https://www.infineon.com/assets/row/public/documents/24/49/infineon-irl540n-datasheet-en.pdf).
