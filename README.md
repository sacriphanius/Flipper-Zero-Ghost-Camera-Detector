# 🎯 Sobe

[English](#english) | [Türkçe](#türkçe)

---

## English

Sobe is a research and educational anti-surveillance tool for Flipper Zero. It turns your device into an infrared camera detector using only internal hardware.

> [!IMPORTANT]
> **Aesthetic Note**: Designed to match the classic Flipper Zero orange-and-black aesthetic.

### 🚀 Core Features
- **Passive Surveillance**: Scans for the 38kHz modulation typical in night-vision IR LEDs.
- **Active Reflection Sweep**: Sends varied IR pulses to detect lens "backscatter" (reflections).
- **Probability Scoring**: A heuristic-based 0-100% score for potential camera presence.
- **Directional Scanning**: Use physical rotation to find the exact signal peak.

### 🛠 How to Use
1. **Initialize**: Walk into the room and let the `Ambient` level stabilize. This represents background IR noise.
2. **Scanning**: Move the Flipper slowly. The `Probability` score indicates 38kHz signal matches (typical for IR cameras).
3. **Active Mode**: Press **OK** to start the IR sweep. Point at suspected objects.
4. **Pinpoint**: If a spike occurs, hold the Flipper still. The `Reflect` level will peak when aimed at a reflective lens during an active sweep.

### 🔍 Testing Without a Camera
To understand the logic and verify the app:
- [x] Analyze current implementation of ambient and reflect detection <!-- id: 0 -->
- [x] Fix logic bugs in `analysis.c` or related files <!-- id: 2 -->
- [x] Review README.md for inaccuracies <!-- id: 1 -->
- [ ] Verify the fix with the user <!-- id: 3 -->
- **Remote Controls**: Point any TV/AC remote at the Flipper and press a button. The `Probability` will jump because remotes use similar 38kHz modulation.
- **Mirrors**: In Active Mode, point the Flipper at a mirror. You will see a high `Reflect` spike, simulating how a glass lens reflects IR light.
- **Darkness vs Light**: Test in a pitch-black room vs sunlight to see how IR noise affects the `Ambient` baseline.

> [!WARNING]
> For **educational use only**. Results may vary based on environmental IR noise and camera hardware.

---

## Türkçe

Sobe, Flipper Zero için geliştirilmiş bir araştırma ve eğitim amaçlı anti-gözetleme aracıdır. Cihazınızı, sadece dahili donanım kullanarak gizli bir kızılötesi kamera dedektörüne dönüştürür.

> [!NOTE]
> **Tasarım**: Uygulama Flipper Zero'nun ikonik turuncu-siyah estetiğine sadık kalınarak dökümante edilmiştir.

### 🚀 Temel Özellikler
- **Pasif Gözetleme**: Gece görüş kameralarında yaygın olan 38kHz modülasyonu tarar.
- **Aktif Yansıma Taraması**: Mercek yansımalarını (backscatter) tespit etmek için IR darbeleri yayar.
- **Olasılık Puanlama**: Sezgisel algoritmalarla %0-100 arası kamera tespit güven skoru.
- **Yönsel Tarama**: Cihazı döndürerek sinyal kaynağının en güçlü olduğu noktayı bulma.

### 🛠 Nasıl Kullanılır?
1. **Başlangıç**: Odaya girin ve `Ambient` (Ortam) seviyesinin stabilize olmasını bekleyin. Bu, arka plan IR gürültüsünü temsil eder.
2. **Tarama**: Flipper'ı yavaşça döndürün. `Probability` (Olasılık) skoru, IR kameralar için tipik olan 38kHz sinyal eşleşmelerini gösterir.
3. **Aktif Mod**: Aktif Taramayı başlatmak için **OK** tuşuna basın. Şüpheli nesnelere doğrultun.
4. **Tespit**: Bir sıçrama olursa, Flipper'ı sabit tutun. Aktif tarama sırasında bir merceğe odaklandığında `Reflect` (Yansıma) seviyesi tepe yapacaktır.

### 🔍 Kamerasız Ortamda Test Etme
Çalışma mantığını kavramak ve uygulamayı doğrulamak için:
- **Uzaktan Kumandalar**: Herhangi bir TV/Klima kumandasını Flipper'a doğrultun ve bir tuşa basın. Kumandalar 38kHz modülasyon kullandığı için `Probability` skoru yükselecektir.
- **Aynalar**: Aktif Moddayken Flipper'ı bir aynaya doğrultun. Bir merceğin IR ışığını nasıl yansıttığını simüle eden yüksek bir `Reflect` sıçraması göreceksiniz.
- **Karanlık vs Işık**: Ortamdaki IR gürültüsünün `Ambient` (Ortam) temel hattını nasıl etkilediğini görmek için tamamen karanlık bir oda ile güneş ışığı altında farkı test edin.

> [!CAUTION]
> **Sadece eğitim amaçlıdır**. Çevresel IR gürültüsüne ve kamera donanımına bağlı olarak sonuçlar değişkenlik gösterebilir.

---

### 🏗 Mimari Şema

```mermaid
graph TD
    A[Sobe Core] --> B[IR Worker Thread]
    A --> C[Analysis Thread]
    B -- Ham Sinyallar --> C
    C -- Olasılık Verisi --> D[Kullanıcı Arayüzü]
    D -- Aktif Tarama Komutu --> B
```
