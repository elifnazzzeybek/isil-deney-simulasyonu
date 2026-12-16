# Isıl Deney Simülasyonu

C diliyle yazılmış, konsol tabanlı ısıl deney simülasyonu. Algoritmalar ve Programlama proje ödevi (Bursa Teknik Üniversitesi, 2026-2027 Güz).

**Hazırlayan:** Elif Naz Zeybek · 26360859062 · Şube 1

## Deneyler
1. Isı Miktarı
2. Sıcaklık Değişimi
3. Kütle Ölçümü
4. Isı Sığası
5. Boyca Uzama
6. Hacimce Genleşme
7. Isı İletimi
8. Isıtıcı Süresi
9. Isıl Denge (Kalorimetre)

Her deney sekiz malzeme (alüminyum, bakır, demir, gümüş, altın, kurşun, titanyum, cam) için hesaplanır; en yüksek ve en düşük sonuç belirtilir.

## Özellikler
- Pointer aritmetiği ile dizi erişimi
- `malloc` / `free` ile dinamik bellek yönetimi
- Hatalı girişlere karşı doğrulama

## Derleme ve çalıştırma
```
gcc *.c -o isil_deney -lm
./isil_deney
```
Menüde `0` seçildiğinde oturum özeti gösterilir ve program kapanır.
