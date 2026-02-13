# EdgeInfer-Cpp: Smart Battery Management System (BMS)

Bu proje, C++ ile sıfırdan geliştirilen bir yapay zeka çıkarım motorudur (Inference Engine).
Aşağıdaki özellikleri içerir:
1.  **Güvenlik Katmanı:** Anlık voltaj/sıcaklık kontrolü.
2.  **Trend Analizi:** Günlük istatistik takibi.
3.  **Yapay Zeka:** Derin Öğrenme ile batarya sağlığı (SOH) tahmini.

## Başlangıç

Docker ile derlemek için:
```bash
docker build -t edgeinfer .
docker run -it -v $(pwd):/app edgeinfer
```
