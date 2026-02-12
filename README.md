# 🎯 Sobe - Advanced IR Camera Detector

[English](#english) | [Türkçe](#türkçe)

---

## English

Sobe is a research and educational anti-surveillance tool for Flipper Zero. It turns your device into a professional-grade infrared camera detector with advanced hardware configuration options.

### 🚀 Core Features
- **Passive Surveillance**: Scans for 38kHz modulation typical in night-vision IR LEDs
- **Active Reflection Sweep**: Sends IR pulses to detect lens "backscatter" (reflections)
- **Hardware Selection**: Choose between Internal Loop, External TX (Torch), or External RX (Sensor) modes
- **Peak Hold**: Captures and displays transient reflection spikes for easier detection
- **High-Speed Scanning**: 40Hz scan rate with 100ms response time for real-time feedback
- **Probability Scoring**: Heuristic-based 0-100% confidence score for camera presence

### 🛠 How to Use

#### Basic Operation
1. **Launch**: Start the app. Wait for the splash screen to disappear
2. **Passive Mode**: The app starts in Passive Mode, monitoring ambient IR noise
3. **Active Sweep**: Press **OK** to open the Hardware Selection menu

#### Hardware Selection (Active Sweep)
When you press **OK** in Passive Mode, a popup appears with three options:

- **← Internal Loop** (Default - Safe Mode)
  - Uses Flipper's internal TX and RX in time-division mode
  - TX → Wait → RX → Repeat
  - No external hardware required
  - Scan rate: ~40Hz

- **↑ Ext TX (Torch Mode)**
  - You provide an external IR torch/flashlight (850nm recommended)
  - Flipper only listens (continuous RX)
  - Eliminates blind spots during transmission
  - Best for: Sweeping large areas with a handheld IR torch

- **↓ Ext RX (Sensor Mode)**
  - Flipper transmits continuously (internal TX)
  - External IR receiver connected to PA7 pin
  - Enables true simultaneous TX/RX
  - Best for: Advanced users with external IR sensors

#### Reading the Display
- **Ambient**: Background IR noise level (0-100%)
- **Reflect**: Reflection strength in Active Mode (0-100%)
- **Probability**: Detection confidence (0-100%)
- **Peak Indicator**: Small line on Reflect bar showing the highest recent signal

### 🔍 Testing Without a Camera
- **Remote Controls**: Point any TV/AC remote at Flipper and press a button. `Probability` will spike (38kHz modulation)
- **Mirrors**: In Active Mode, point at a mirror. High `Reflect` spike simulates lens reflection
- **Darkness vs Light**: Test in different lighting to see how IR noise affects `Ambient` baseline

### 📡 External Hardware Recommendations
- **External TX (Torch)**: 850nm IR flashlight (940nm works but less optimal)
- **External RX (Sensor)**: TSOP38238 or similar 38kHz IR receiver module connected to Flipper's PA7 pin

### 🎯 Detection Tips
1. Move slowly in Active Mode to avoid missing transient reflections
2. Watch the Peak Hold indicator - it remembers brief spikes
3. Use External TX mode for large room sweeps
4. Internal Loop mode is safest and requires no extra hardware

> [!WARNING]
> For **educational use only**. Results may vary based on environmental IR noise and camera hardware.

---

## Türkçe

Sobe, Flipper Zero için geliştirilmiş profesyonel seviye bir kızılötesi kamera dedektörüdür. Gelişmiş donanım yapılandırma seçenekleri sunar.

### 🚀 Temel Özellikler
- **Pasif Gözetleme**: Gece görüş kameralarında yaygın 38kHz modülasyonu tarar
- **Aktif Yansıma Taraması**: Mercek yansımalarını tespit için IR darbeleri yayar
- **Donanım Seçimi**: Internal Loop, External TX (Fener), veya External RX (Sensör) modları
- **Zirve Tutma**: Geçici yansıma sıçramalarını yakalar ve gösterir
- **Yüksek Hızlı Tarama**: Gerçek zamanlı geri bildirim için 40Hz tarama hızı ve 100ms tepki süresi
- **Olasılık Puanlama**: %0-100 arası kamera tespit güven skoru

### 🛠 Nasıl Kullanılır?

#### Temel Kullanım
1. **Başlatma**: Uygulamayı açın. Açılış ekranının kaybolmasını bekleyin
2. **Pasif Mod**: Uygulama Pasif Modda başlar, ortam IR gürültüsünü izler
3. **Aktif Tarama**: Donanım Seçim menüsünü açmak için **OK** tuşuna basın

#### Donanım Seçimi (Aktif Tarama)
Pasif Moddayken **OK** tuşuna bastığınızda üç seçenekli bir popup açılır:

- **← Internal Loop** (Varsayılan - Güvenli Mod)
  - Flipper'ın dahili TX ve RX'ini zaman bölmeli modda kullanır
  - TX → Bekle → RX → Tekrarla
  - Harici donanım gerektirmez
  - Tarama hızı: ~40Hz

- **↑ Ext TX (Fener Modu)**
  - Siz harici bir IR fener/ışık sağlarsınız (850nm önerilir)
  - Flipper sadece dinler (sürekli RX)
  - İletim sırasındaki kör noktaları ortadan kaldırır
  - En iyi kullanım: Elle tutulan IR fenerle geniş alanları tarama

- **↓ Ext RX (Sensör Modu)**
  - Flipper sürekli iletim yapar (dahili TX)
  - PA7 pinine bağlı harici IR alıcı
  - Gerçek eş zamanlı TX/RX sağlar
  - En iyi kullanım: Harici IR sensörlü ileri seviye kullanıcılar

#### Ekranı Okuma
- **Ambient**: Arka plan IR gürültü seviyesi (%0-100)
- **Reflect**: Aktif Moddaki yansıma gücü (%0-100)
- **Probability**: Tespit güven skoru (%0-100)
- **Zirve Göstergesi**: Reflect çubuğundaki küçük çizgi, en yüksek son sinyali gösterir

### 🔍 Kamerasız Test
- **Uzaktan Kumandalar**: Herhangi bir kumandayı Flipper'a doğrultup tuşa basın. `Probability` sıçrar (38kHz modülasyon)
- **Aynalar**: Aktif Modda aynaya doğrultun. Yüksek `Reflect` sıçraması mercek yansımasını simüle eder
- **Karanlık vs Işık**: Farklı ışıklarda test ederek IR gürültüsünün `Ambient` seviyesini nasıl etkilediğini görün

### 📡 Harici Donanım Önerileri
- **Harici TX (Fener)**: 850nm IR el feneri (940nm çalışır ama daha az optimal)
- **Harici RX (Sensör)**: Flipper'ın PA7 pinine bağlı TSOP38238 veya benzeri 38kHz IR alıcı modül

### 🎯 Tespit İpuçları
1. Aktif Modda yavaş hareket edin, geçici yansımaları kaçırmayın
2. Zirve Tutma göstergesini izleyin - kısa sıçramaları hatırlar
3. Geniş oda taramaları için Harici TX modunu kullanın
4. Internal Loop modu en güvenlidir ve ekstra donanım gerektirmez

> [!CAUTION]
> **Sadece eğitim amaçlıdır**. Çevresel IR gürültüsüne ve kamera donanımına bağlı olarak sonuçlar değişkenlik gösterebilir.

---

### 🏗 Architecture

```mermaid
graph TD
    A[Sobe Core] --> B[IR Worker Thread]
    A --> C[Analysis Thread]
    B -- Raw Signals --> C
    C -- Probability Data --> D[User Interface]
    D -- Active Sweep Command --> B
    D -- HW Config Selection --> B
```

### 📊 Technical Specifications
- **Scan Rate**: 40Hz (Internal Loop), Continuous (External modes)
- **Response Time**: 100ms analysis window
- **Peak Hold Decay**: 2 units per 100ms
- **TX Pulse Width**: 10ms @ 38kHz
- **Supported Wavelengths**: 850nm (optimal), 940nm (compatible)

---

**Author**: sacriphanius  
**License**: Educational Use Only  
**Version**: 2.0
