# 5 V / 3,3 V güç modülü — Rev 0.1
Samet Arslan | EasyEDA ve LTspice | 26.12.2026

Tasarım hedefleri: 16 V nominal giriş, harici 5 V/1 A ve 3,3 V/200 mA eş zamanlı yük. Bu değerler garantili anma değerleri değildir.
- U1: TPS54308DDCR; U2: GD30LD1117BWTR-I33 (simülasyonda LT1117-3.3).
- C1: şematik/BOM 10 µF, PCB JSON ve LTspice 4,7 µF. Senkronizasyon gereklidir.
- LTspice: 16 V, 5 Ω ve 16,5 Ω, L1 22 µH Rser=1 mΩ, C7 22 µF Rser=0,5 Ω; .tran 0 20m 0 100n startup; Gear.
- Ham TXT: 11.230.935 satır, 0–20 ms, time / V(v3v3) / V(v5) / V(n002). Orijinal arşiv yükleme boyutu nedeniyle dahil edilmemiştir.
- startup-resampled.csv: 0–20 ms, 10 µs eşit aralıklı doğrusal yeniden örnekleme.
- startup-detail.csv: 4,446–4,470 ms gerçek dışa aktarım örnekleri (13.068).
- steady-detail.csv: 19,95–20 ms gerçek dışa aktarım örnekleri (29.412).
- chart-data.js: interaktif grafikler için detay aralıkları zaman bölümlerindeki min/maks örneklerini koruyacak şekilde azaltılmıştır; sayısal .meas ölçümleri tam simülasyondandır.
- raw-analysis.json: ham dosyadan zaman ağırlıklı ortalama ve extrema kontrolü; dışa aktarımın yuvarlatma hassasiyeti nedeniyle .meas ile son basamaklarda fark bulunur.
- simulation-results.csv: kullanıcının orijinal .meas çıktılarına dayalı sonuçlar.
- Giriş akımı dışa aktarılmadığı için verim hesaplanmadı.
- LDO yaklaşık kaybı 0,326 W (toprak akımı hariç). Fiziksel doğrulama yok.
- PCB DRC 0 / ağ 8/8 ekranı sağlanmıştır; üretim öncesi Gerber konturu, parça değerleri, termal koşullar, DCR/ESR ve kararlılık doğrulanmalıdır.
- Harici TPS54308_TRANS modeli ve sembolü simülasyon kaynak paketine dahil değildir.
