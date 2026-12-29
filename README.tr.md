# SeraPilot — Çevrimdışı Mini Sera Denetleyicisi

ESP32, BME280 ile sıcaklık/nem/basıncı ve kapasitif toprak nem sensörünü okur. Histerezisli eşiklerle fan ve pompa sürücü çıkışlarını yönetir; verileri seri porttan CSV biçiminde verir. İnternet, API veya bulut gerekmez.

## Gerekenler
- Klasik ESP32 DevKit
- BME280 I²C modülü (varsayılan adres 0x76)
- Kapasitif analog toprak nem sensörü
- Düşük gerilimli pompa/fan ve uygun MOSFET sürücüler (ilk testte LED kullan)

## Bağlantılar
BME280 SDA → GPIO21, SCL → GPIO22; sensör beslemesini modülünün izin verdiği gerilime göre bağla. Toprak sensörü analog çıkışı → GPIO34. Pompa sürücü girişi → GPIO26; fan sürücü girişi → GPIO27. Sensör ve ESP32 GND ortak olmalı. Pompa/fanı GPIO'dan besleme; motor yükleri için uygun sürücü, ayrı besleme ve gerekirse flyback diyodu kullan.

## Çalıştırma ve kalibrasyon
PlatformIO ile derle/yükle; seri monitörü 115200 baud aç. Kuru ve ıslak toprak ölçümlerine göre kaynakta DRY/WET kalibrasyon değerlerini ayarla. Eşikler varsayımdır; bitki ve sensörüne göre yeniden seç. Açılışta çıkışlar kapalı başlar; sensör başlatma hatasında da kapalı kalır.

## Sınırlar
Bu düzenek ürün/bitki güvenliği garantisi vermez. Suyu ve elektroniği fiziksel olarak ayır; kaçak ve aşırı akım koruması kullan. Şebeke gerilimi bağlama. Donanım doğrulaması yapılmadı.
