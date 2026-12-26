# Projeleri güncelleme

Site GitHub Pages üzerinde statik HTML olarak çalışır. Yayınlama sırasında Python gerekmez.

Yeni proje eklemek veya mevcut bir projenin açıklamasını, durumunu ve teknik detaylarını değiştirmek için:

1. project-data.json içinde ilgili projenin kaydını bulun.
2. Türkçe (tr) ve İngilizce (en) başlık/açıklamaları güncelleyin.
3. status alanı boş (null) kalabilir. Alternatifler: design, simulation, research, prototype, complete. Yalnızca doğrulanmış proje durumu ekleyin.
4. sections alanında her proje için içindekiler listesine otomatik eklenen teknik başlıklar ve paragraflar bulunur.
5. Bilgisayarınızda Python 3 varsa, repository ana dizininde `python tools/update_projects.py` komutunu çalıştırın.
6. Oluşan index.html ve projects/ klasörünü GitHub'a yükleyin.

Script mevcut ana sayfanın yalnızca proje bölümünü ve veri dosyasındaki proje detay sayfalarını yeniden oluşturur. Manuel proje metni düzenlemeleri yeniden üretildiğinde kaybolur; proje içeriklerini veri dosyasından değiştirmek gerekir. Hakkımda, deneyim, yetkinlikler ve iletişim bölümleri korunur.

Proje görselleri ve SEO/favicon ayrı bir sonraki aşamada eklenecektir.

Özel tasarımlı dört proje sayfası otomatik üretimden korunur. Yeni özel sayfalar için tools/update_projects.py içindeki CUSTOM eşlemesini güncelleyin.
