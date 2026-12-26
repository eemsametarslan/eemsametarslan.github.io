# Proteus V1.1
1. PIC18-Speed-Measurement.pdsprj dosyasını Proteus'ta aç (kayıtlı dosya Proteus 9.02 biçiminde).
2. PIC özellikleri > Program File alanında, bu arşivdeki `../firmware-v1.1/yeniradarpic18sim.X/dist/default/production/yeniradarpic18sim.X.production.hex` dosyasını yeniden seç. Orijinal pdsprj yerel Windows yolunu içerdiğinden otomatik çalışması garanti değildir.
3. Clock Frequency 8 MHz. VCC/VDD = 5 V, VSS/GND = 0 V. RB0/RB1 LOGICSTATE başlangıç değeri 1 (pasif).
4. Oscilloscope A = RC2, B = RB0, C = RB1. Flaşör için 100 ms/div ve A kanalını 2 V/div, DC seç.
5. Testler elle LOGICSTATE ve butonlarla yapılmıştır; zaman kontrollü hassasiyet testi veya fiziksel kalibrasyon yapılmamıştır.
Kişisel .workspace dosyası dışarıda bırakılmıştır. Proteus projesinin içeriği değiştirilmedi; başka bilgisayarda yeniden açılması bu paketleme sırasında denenemedi.
