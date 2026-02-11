# 🎯 Sobe: Ghost Camera Detector

[English](#english) | [Türkçe](#türkçe)

---

## English

Sobe is an advanced anti-surveillance tool for the Flipper Zero, designed to detect hidden infrared (IR) cameras. It combines passive signal analysis with an active reflection sweep to pinpoint potential threats.

### 🌟 New Features v1.1
- **🛰️ Auto External Module Support**: Automatically detects and uses external IR modules (GPIO Pin 7) to enhance range and sensitivity.
- **🚨 Haptic & Visual Feedback**: 
  - 🟡 **Yellow LED**: Mid-level probability detected (>50%).
  - 🔴 **Red LED + Vibration**: High-level threat detected (>80%).
- **📱 Smart UI Indicators**: Real-time **INT** (Internal) or **EXT** (External) status display.
- **⚡ System Optimization**: Tiered notification system to ensure zero-lag performance.

### 🚀 Core Features
- **Passive Surveillance**: Scans for the 38kHz modulation typical in night-vision IR LEDs.
- **Active Reflection Sweep**: Sends varied IR pulses to detect lens "backscatter" (reflections).
- **Probability Scoring**: A heuristic-based 0-100% score for potential camera presence.
- **Directional Scanning**: Use physical rotation to find the exact signal peak.

### 🛠 How to Use
1. **Initialize**: Walk into the room and let the `Ambient` level stabilize.
2. **Scanning**: Move the Flipper slowly. The `Probability` score indicates 38kHz signal matches.
3. **Active Mode**: Press **OK** to start the IR sweep. Point at suspected objects.
4. **Pinpoint**: If a spike occurs, look for the peak `Reflect` value.
5. **Exterior Support**: Plug an external IR module into the GPIO pins; the indicator will switch to **EXT** automatically.

### 🔍 Validation
- **Remote Controls**: Point any TV/AC remote at the Flipper - `Probability` will spike.
- **Mirrors**: In Active Mode, point at a mirror to see the `Reflect` spike.

> [!WARNING]
> For **educational use only**. Results may vary based on environmental IR noise.

---

## Türkçe

Sobe, Flipper Zero için geliştirilmiş, gizli kızılötesi (IR) kameraları tespit etmeye yarayan gelişmiş bir anti-gözetleme aracıdır. Potansiyel tehditleri belirlemek için pasif sinyal analizi ile aktif yansıma taramasını birleştirir.

### 🌟 Yeni Özellikler v1.1
- **🛰️ Otomatik Harici Modül Desteği**: GPIO (Pin 7) üzerinden takılan harici IR modüllerini otomatik tanır ve menzili artırır.
- **🚨 Görsel ve Dokunsal Geri Bildirim**:
  - 🟡 **Sarı LED**: Orta seviye olasılık tespiti (>%50).
  - 🔴 **Kırmızı LED + Titreşim**: Yüksek seviye tehdit tespiti (>%80).
- **📱 Akıllı Arayüz Göstergeleri**: Sağ üst köşede gerçek zamanlı **INT** (Dahili) veya **EXT** (Harici) durum göstergesi.
- **⚡ Sistem Optimizasyonu**: Donmaları önleyen, kademeli bildirim sistemi.

### 🚀 Temel Özellikler
- **Pasif Gözetleme**: Gece görüş kameralarındaki 38kHz modülasyonu tarar.
- **Aktif Yansıma Taraması**: Mercek yansımalarını (backscatter) bulmak için IR darbeleri yayar.
- **Olasılık Puanlama**: Gelişmiş algoritmalarla %0-100 arası tespit güven skoru.
- **Yönsel Tarama**: Cihazı döndürerek en güçlü sinyal kaynağını bulma.

### 🛠 Nasıl Kullanılır?
1. **Başlangıç**: Odaya girin ve `Ambient` (Ortam) seviyesinin durulmasını bekleyin.
2. **Tarama**: Flipper'ı yavaşça hareket ettirin. `Probability` skoru IR kamera eşleşmelerini gösterir.
3. **Aktif Mod**: Aktif Taramayı başlatmak için **OK** tuşuna basın. Şüpheli nesnelere doğrultun.
4. **Tespit**: Bir sıçrama olduğunda, en yüksek `Reflect` değerine odaklanın.
5. **Harici Modül**: GPIO pinlerine harici IR modülü takın; gösterge otomatik olarak **EXT** moduna geçecektir.

### 🔍 Doğrulama
- **Uzaktan Kumandalar**: TV/Klima kumandası kullanın - `Probability` skoru yükselecektir.
- **Aynalar**: Aktif Moddayken aynaya doğrultun; `Reflect` sıçramasını göreceksiniz.

> [!CAUTION]
> **Sadece eğitim amaçlıdır**. Çevresel IR gürültüsü sonuçları etkileyebilir.

---

### 🏗 Architecture

```mermaid
graph TD
    A[Sobe Core] --> B[IR Worker Thread]
    A --> C[Analysis Thread]
    B -- Raw Signals --> C
    C -- Probability Data --> D[UI & Notifications]
    D -- Active Sweep CMD --> B
    E[GPIO Sensor] -- Auto Detect --> A
```
