# TPS54308 | 5 V Senkron Buck Regülatör
**Samet Arslan — Aralık 2026**

![PCB 3D görünümü](assets/pcb-3d-cover.webp)

[Portföy sayfası (TR/EN)](index.html) · [Kart datasheet’i (PDF)](docs/5V-REG_Datasheet_Rev_0.1.pdf) · [Ayrıntılı teknik rapor (PDF)](docs/TPS54308_5V_Buck_Regulator_Teknik_Rapor_V2.pdf)

## Proje
16 V DC girişten nominal 5 V üretmek için TPS54308 tabanlı kompakt senkron buck regülatör. EasyEDA şematik ve PCB tasarımı; LTspice geçici rejim ve kararlı durum analizi.

| Parametre | Sonuç |
|---|---:|
| Giriş / yük | 16 V / 5 Ω |
| Ortalama çıkış (10–15 ms) | 4,9316 V |
| Çıkış ripple (10–15 ms) | 2,931 mVpp |
| Maksimum çıkış (0–15 ms) | 4,9392 V |
| Başlatma (%99 kararlı ortalama) | 5,030 ms |
| Ortalama yük akımı | 0,9863 A |
| Bobin akımı min–maks | 0,7413–1,2341 A |
| Medyan anahtarlama frekansı | 346,4 kHz |
| Ortalama giriş / yük gücü | 5,9352 / 4,8641 W |
| Model verimi | %81,95 |

**Önemli:** Simülasyonda L1 seri direnci 1 Ω; hesaplanan yaklaşık 0,993 W direnç kaybı model verimini güçlü biçimde etkiler. Bu değer fiziksel kart verimi değildir. Gerçek DCR doğrulanmalı ve simülasyon yenilenmelidir.

PCB ekran ölçüleri 30,861 × 18,288 mm. Gerber kontur dış sınırları 30,861 × 18,415 mm; 0,127 mm fark ve küçük çizgi ucu üretim öncesi CAM incelemesi gerektirir. DRC raporu yoktur. 3 A entegre derecelendirmesidir; gerçek kartın 3 A çıkış performansı, verimi, EMI ve termal davranışı doğrulanmamıştır.

## Dosyalar
- `assets/`: özgün görseller ve ham veriden yeniden çizilen grafikler.
- `design/`: orijinal Gerber, BOM, PCB SVG.
- `simulation/`: özgün ASC/PLT ve kişisel yol bilgileri temizlenmiş log. Modelin LIB/ASY dosyaları eksik.
- `data/`: normalize BOM, RAW analiz özeti, seçili CSV ve ayar kaydı.
- `docs/`: 4 sayfalık ön datasheet (Rev. 0.1) ve 7 sayfalık ayrıntılı teknik rapor.

Büyük RAW/TXT kayıtları GitHub sınırları nedeniyle eklenmedi. Düzenlenebilir EasyEDA projesi ve LTspice model dosyaları paylaşılmadığından tam yeniden üretilebilirlik sağlanmamıştır.

![Başlatma](assets/startup-waveform.png)
![Anahtarlama dalga şekilleri](assets/switching-waveforms.png)

## English
Compact TPS54308-based synchronous DC-DC converter designed for a nominal 5 V output. EasyEDA schematic and PCB layout, LTspice transient simulation, and numerical post-processing of the original RAW record. At 16 V input and a 5 Ω load, average output is 4.9316 V, ripple is 2.931 mVpp, startup is about 5.030 ms, and model efficiency is 81.95%. The model uses 1 Ω inductor series resistance, producing about 0.993 W loss; efficiency is not physically measured. The IC rating of 3 A is not a validated board rating. Hardware, DRC, CAM and thermal validation remain pending.

Reference: [Texas Instruments TPS54308 datasheet](https://www.ti.com/lit/ds/symlink/tps54308.pdf).
