#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define MALZEME_SAYISI 8
#define C_SU 4186.0

/* --- Yardımcı Fonksiyon Bildirimleri --- */
void tamponTemizle(void);
void metinOku(const char *istek, char *hedef, int boyut);
int tamSayiOku(const char *istek);
double ondalikOku(const char *istek);
double pozitifYap(double deger, const char *alanAdi);
void adYaz(const char *ad);
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);
void tutanakBasligiYazdir(const char *muhendisAdi, const char *sicilNo, int deneyNo, const char *deneyAdi);
void menuyuYazdir(void);

/* --- 9 Deney Fonksiyonunun Bildirimleri --- */
void deney1IsiMiktari(const char **malzemeler, const double *ozgulIsi,
                      const char *muhendisAdi, const char *sicilNo,
                      const double *m, const double *deltaT);
void deney2SicaklikDegisimi(const char **malzemeler, const double *ozgulIsi,
                            const char *muhendisAdi, const char *sicilNo,
                            const double *Q, const double *m);
void deney3KutleOlcum(const char **malzemeler, const double *ozkutle,
                      const char *muhendisAdi, const char *sicilNo,
                      const double *V);
void deney4IsiSigasi(const char **malzemeler, const double *ozkutle, const double *ozgulIsi,
                     const char *muhendisAdi, const char *sicilNo,
                     const double *V);
void deney5BoycaUzama(const char **malzemeler, const double *uzamaKat,
                      const char *muhendisAdi, const char *sicilNo,
                      const double *L0, const double *deltaT);
void deney6HacimceGenlesme(const char **malzemeler, const double *uzamaKat,
                           const char *muhendisAdi, const char *sicilNo,
                           const double *V0, const double *deltaT);
void deney7IsiIletimi(const char **malzemeler, const double *iletkenlik,
                      const char *muhendisAdi, const char *sicilNo,
                      const double *A, const double *d,
                      const double *T1, const double *T2);
void deney8IsiticiSuresi(const char **malzemeler, const double *ozgulIsi,
                         const char *muhendisAdi, const char *sicilNo,
                         const double *m, const double *deltaT, const double *P);
void deney9IsilDenge(const char **malzemeler, const double *ozgulIsi,
                     const char *muhendisAdi, const char *sicilNo,
                     const double *m1, const double *T1,
                     const double *m2, const double *T2);

int main(void) {
    /* Bölüm 2.0'daki sırayla paralel malzeme dizileri (struct kullanılmamıştır) */
    const char *malzemeler[MALZEME_SAYISI] = {
        "Alüminyum", "Bakır", "Demir", "Gümüş",
        "Altın", "Kurşun", "Titanyum", "Cam"
    };
    const double ozgulIsi[MALZEME_SAYISI] = {
        900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0
    };
    const double ozkutle[MALZEME_SAYISI] = {
        2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0
    };
    const double uzamaKat[MALZEME_SAYISI] = {
        23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6
    };
    const double iletkenlik[MALZEME_SAYISI] = {
        237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0
    };

    char muhendisAdi[100];
    char sicilNo[50];
    int secim;
    int deneySayisi = 0;

#ifdef _WIN32
    SetConsoleOutputCP(65001); /* Türkçe harfler için UTF-8 çıktı */
#endif

    printf("====================================================\n");
    printf("   MALZEME LABORATUVARI ISIL DENEY SİMÜLASYONU\n");
    printf("====================================================\n");

    metinOku("Mühendis Adı Soyadı : ", muhendisAdi, (int)sizeof(muhendisAdi));
    metinOku("Laboratuvar Sicil No: ", sicilNo, (int)sizeof(sicilNo));

    do {
        menuyuYazdir();
        secim = tamSayiOku("Seçiminiz (0-9): ");

        while (secim < 0 || secim > 9) {
            printf("Uyarı: Geçersiz seçim (%d)! Lütfen 0 ile 9 arasında bir değer giriniz.\n", secim);
            secim = tamSayiOku("Seçiminiz (0-9): ");
        }

        switch (secim) {
            case 1: {
                double m = pozitifYap(ondalikOku("Cismin kütlesi m (kg): "), "Kütle");
                double deltaT = ondalikOku("Sıcaklık değişimi ΔT (°C): ");
                deney1IsiMiktari(malzemeler, ozgulIsi, muhendisAdi, sicilNo, &m, &deltaT);
                deneySayisi++;
                break;
            }
            case 2: {
                double Q = ondalikOku("Cisme verilen ısı Q (J): ");
                double m;
                do {
                    m = pozitifYap(ondalikOku("Cismin kütlesi m (kg): "), "Kütle");
                    if (m == 0.0) {
                        printf("Uyarı: Kütle sıfır olamaz (sıfıra bölme hatası)! Yeniden giriniz.\n");
                    }
                } while (m == 0.0);
                deney2SicaklikDegisimi(malzemeler, ozgulIsi, muhendisAdi, sicilNo, &Q, &m);
                deneySayisi++;
                break;
            }
            case 3: {
                double V = pozitifYap(ondalikOku("Numunenin hacmi V (m^3): "), "Hacim");
                deney3KutleOlcum(malzemeler, ozkutle, muhendisAdi, sicilNo, &V);
                deneySayisi++;
                break;
            }
            case 4: {
                double V = pozitifYap(ondalikOku("Numunenin hacmi V (m^3): "), "Hacim");
                deney4IsiSigasi(malzemeler, ozkutle, ozgulIsi, muhendisAdi, sicilNo, &V);
                deneySayisi++;
                break;
            }
            case 5: {
                double L0 = pozitifYap(ondalikOku("Çubuğun ilk boyu L0 (m): "), "İlk boy");
                double deltaT = ondalikOku("Sıcaklık değişimi ΔT (°C): ");
                deney5BoycaUzama(malzemeler, uzamaKat, muhendisAdi, sicilNo, &L0, &deltaT);
                deneySayisi++;
                break;
            }
            case 6: {
                double V0 = pozitifYap(ondalikOku("Cismin ilk hacmi V0 (m^3): "), "İlk hacim");
                double deltaT = ondalikOku("Sıcaklık değişimi ΔT (°C): ");
                deney6HacimceGenlesme(malzemeler, uzamaKat, muhendisAdi, sicilNo, &V0, &deltaT);
                deneySayisi++;
                break;
            }
            case 7: {
                double A = pozitifYap(ondalikOku("Levhanın yüzey alanı A (m^2): "), "Alan");
                double d;
                do {
                    d = pozitifYap(ondalikOku("Levhanın kalınlığı d (m): "), "Kalınlık");
                    if (d == 0.0) {
                        printf("Uyarı: Kalınlık sıfır olamaz (sıfıra bölme hatası)! Yeniden giriniz.\n");
                    }
                } while (d == 0.0);
                double T1 = ondalikOku("Sıcak taraf sıcaklığı T1 (°C): ");
                double T2 = ondalikOku("Soğuk taraf sıcaklığı T2 (°C): ");
                deney7IsiIletimi(malzemeler, iletkenlik, muhendisAdi, sicilNo, &A, &d, &T1, &T2);
                deneySayisi++;
                break;
            }
            case 8: {
                double m = pozitifYap(ondalikOku("Cismin kütlesi m (kg): "), "Kütle");
                double deltaT;
                double P;
                do {
                    deltaT = ondalikOku("İstenen sıcaklık artışı ΔT (°C): ");
                    if (deltaT < 0.0) {
                        printf("Uyarı: Isıtıcı soğutma yapamaz, ΔT negatif olamaz! Yeniden giriniz.\n");
                    }
                } while (deltaT < 0.0);
                do {
                    P = pozitifYap(ondalikOku("Isıtıcının gücü P (W): "), "Güç");
                    if (P == 0.0) {
                        printf("Uyarı: Güç sıfır olamaz (sıfıra bölme hatası)! Yeniden giriniz.\n");
                    }
                } while (P == 0.0);
                deney8IsiticiSuresi(malzemeler, ozgulIsi, muhendisAdi, sicilNo, &m, &deltaT, &P);
                deneySayisi++;
                break;
            }
            case 9: {
                double m1 = pozitifYap(ondalikOku("Malzeme kütlesi m1 (kg): "), "Malzeme kütlesi (m1)");
                double T1 = ondalikOku("Malzemenin ilk sıcaklığı T1 (°C): ");
                double m2 = pozitifYap(ondalikOku("Su kütlesi m2 (kg): "), "Su kütlesi (m2)");
                double T2 = ondalikOku("Suyun ilk sıcaklığı T2 (°C): ");
                while (m1 == 0.0 && m2 == 0.0) {
                    printf("Uyarı: m1 ve m2 aynı anda sıfır olamaz (sıfıra bölme hatası)! İki değeri yeniden giriniz.\n");
                    m1 = pozitifYap(ondalikOku("Malzeme kütlesi m1 (kg): "), "Malzeme kütlesi (m1)");
                    m2 = pozitifYap(ondalikOku("Su kütlesi m2 (kg): "), "Su kütlesi (m2)");
                }
                deney9IsilDenge(malzemeler, ozgulIsi, muhendisAdi, sicilNo, &m1, &T1, &m2, &T2);
                deneySayisi++;
                break;
            }
            case 0:
                printf("\n====================================================\n");
                printf("OTURUM ÖZETİ\n");
                printf("Mühendis: %s | Sicil No: %s\n", muhendisAdi, sicilNo);
                printf("Bu oturumda toplam %d deney gerçekleştirildi.\n", deneySayisi);
                printf("Program sonlandırıldı. İyi çalışmalar!\n");
                printf("====================================================\n");
                break;
        }
    } while (secim != 0);

    return 0;
}

/* --- Yardımcı Fonksiyonlar --- */

void tamponTemizle(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void metinOku(const char *istek, char *hedef, int boyut) {
    do {
        printf("%s", istek);
        if (fgets(hedef, boyut, stdin) == NULL) {
            exit(0); /* girdi akışı kapandı */
        }
        size_t yeniSatirKonum = strcspn(hedef, "\n");
        if (*(hedef + yeniSatirKonum) == '\n') {
            *(hedef + yeniSatirKonum) = '\0';
        } else {
            tamponTemizle();
        }
        if (*hedef == '\0') {
            printf("Uyarı: Bu alan boş bırakılamaz!\n");
        }
    } while (*hedef == '\0');
}

/* Satırın tamamı tam sayı değilse kabul etmez */
int tamSayiOku(const char *istek) {
    char satir[64];
    char *son;
    long deger;
    while (1) {
        metinOku(istek, satir, (int)sizeof(satir));
        deger = strtol(satir, &son, 10);
        if (son != satir && *son == '\0') {
            return (int)deger;
        }
        printf("Uyarı: Lütfen geçerli bir tam sayı giriniz.\n");
    }
}

/* Satırın tamamı sayı değilse kabul etmez; deger - deger != 0 ise inf/nan'dır */
double ondalikOku(const char *istek) {
    char satir[64];
    char *son;
    double deger;
    while (1) {
        metinOku(istek, satir, (int)sizeof(satir));
        deger = strtod(satir, &son);
        if (son != satir && *son == '\0' && deger - deger == 0.0) {
            return deger;
        }
        printf("Uyarı: Geçerli bir sayı giriniz (ondalık için nokta).\n");
    }
}

/* Negatif olamayacak büyüklükler yalnızca ternary (?:) ile mutlak değere çevrilir */
double pozitifYap(double deger, const char *alanAdi) {
    double sonuc = (deger < 0.0) ? -deger : deger;
    (deger < 0.0)
        ? (void)printf("Uyarı: %s negatif olamaz. Mutlak değeri (%g) kullanılacaktır.\n", alanAdi, sonuc)
        : (void)0;
    return sonuc;
}

/* UTF-8 devam baytlarını saymadan adı 10 karakter genişliğe tamamlar */
void adYaz(const char *ad) {
    const char *p;
    int uzunluk = 0;
    for (p = ad; *p != '\0'; p++) {
        if ((*p & 0xC0) != 0x80) {
            uzunluk++;
        }
    }
    printf("%s%*s", ad, 10 - uzunluk, "");
}

/* Yalnızca pointer aritmetiği kullanır; eşitlikte küçük indis korunur */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    if (sonuclar == NULL || n <= 0 || maxIndis == NULL || minIndis == NULL) {
        return;
    }
    *maxIndis = 0;
    *minIndis = 0;
    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

void tutanakBasligiYazdir(const char *muhendisAdi, const char *sicilNo, int deneyNo, const char *deneyAdi) {
    printf("\n----------------------------------------------------\n");
    printf("DENEY TUTANAĞI\n");
    printf("Mühendis : %s\n", muhendisAdi);
    printf("Sicil No : %s\n", sicilNo);
    printf("Deney %d  : %s\n", deneyNo, deneyAdi);
    printf("----------------------------------------------------\n");
}

void menuyuYazdir(void) {
    printf("\n=================== DENEY MENÜSÜ ===================\n");
    printf("1. Isı Miktarı Deneyi\n");
    printf("2. Sıcaklık Değişimi Deneyi\n");
    printf("3. Kütle Ölçüm Deneyi\n");
    printf("4. Isı Sığası Deneyi\n");
    printf("5. Boyca Uzama Deneyi\n");
    printf("6. Hacimce Genleşme Deneyi\n");
    printf("7. Isı İletimi Deneyi\n");
    printf("8. Isıtıcı Süresi Deneyi\n");
    printf("9. Isıl Denge (Kalorimetre) Deneyi\n");
    printf("0. Çıkış ve Oturum Özeti\n");
    printf("====================================================\n");
}

/* --- 9 Deney Fonksiyonu --- */

void deney1IsiMiktari(const char **malzemeler, const double *ozgulIsi,
                      const char *muhendisAdi, const char *sicilNo,
                      const double *m, const double *deltaT) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı (malloc başarısız)!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*m) * (*(ozgulIsi + i)) * (*deltaT);
    }

    tutanakBasligiYazdir(muhendisAdi, sicilNo, 1, "Isı Miktarı");
    printf("Girdiler : m = %.10g kg, ΔT = %.10g °C\n\n", *m, *deltaT);

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        adYaz(*(malzemeler + i));
        printf(": Q = %12.2f J\n", *(sonuclar + i));
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("\nEn yüksek : %s (%.2f J)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f J)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));

    if (*deltaT < 0.0) {
        printf("Yorum     : ΔT negatif olduğundan cisim ısı verdi.\n");
    } else if (*deltaT > 0.0) {
        printf("Yorum     : ΔT pozitif olduğundan cisim ısı aldı. Aynı kütle ve sıcaklık artışında özgül ısısı yüksek malzeme daha fazla ısı gerektirir.\n");
    } else {
        printf("Yorum     : Sıcaklık değişimi olmadığı için ısı alışverişi olmadı.\n");
    }

    free(sonuclar);
    sonuclar = NULL;
}

void deney2SicaklikDegisimi(const char **malzemeler, const double *ozgulIsi,
                            const char *muhendisAdi, const char *sicilNo,
                            const double *Q, const double *m) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı (malloc başarısız)!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*Q) / ((*m) * (*(ozgulIsi + i)));
    }

    tutanakBasligiYazdir(muhendisAdi, sicilNo, 2, "Sıcaklık Değişimi");
    printf("Girdiler : Q = %.10g J, m = %.10g kg\n\n", *Q, *m);

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        adYaz(*(malzemeler + i));
        printf(": ΔT = %10.2f °C\n", *(sonuclar + i));
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("\nEn yüksek : %s (%.2f °C)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f °C)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));

    if (*Q < 0.0) {
        printf("Yorum     : Cisim ısı kaybettiği için sıcaklık azaldı (soğuma).\n");
    } else if (*Q > 0.0) {
        printf("Yorum     : Özgül ısısı düşük malzemenin (ör. Kurşun) sıcaklığı aynı ısıda daha fazla artar.\n");
    } else {
        printf("Yorum     : Isı alışverişi olmadığı için sıcaklık değişmedi.\n");
    }

    free(sonuclar);
    sonuclar = NULL;
}

void deney3KutleOlcum(const char **malzemeler, const double *ozkutle,
                      const char *muhendisAdi, const char *sicilNo,
                      const double *V) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı (malloc başarısız)!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(ozkutle + i)) * (*V);
    }

    tutanakBasligiYazdir(muhendisAdi, sicilNo, 3, "Kütle Ölçüm");
    printf("Girdiler : V = %.10g m^3\n\n", *V);

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        adYaz(*(malzemeler + i));
        printf(": m = %12.2f kg\n", *(sonuclar + i));
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("\nEn yüksek : %s (%.2f kg)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f kg)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("Yorum     : Aynı hacimde özkütlesi en büyük malzeme en ağır sonucu verir.\n");

    free(sonuclar);
    sonuclar = NULL;
}

void deney4IsiSigasi(const char **malzemeler, const double *ozkutle, const double *ozgulIsi,
                     const char *muhendisAdi, const char *sicilNo,
                     const double *V) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı (malloc başarısız)!\n");
        return;
    }

    /* İki farklı malzeme dizisi birlikte kullanılır: önce kütle, sonra ısı sığası bulunur */
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double kutle = (*(ozkutle + i)) * (*V);
        *(sonuclar + i) = kutle * (*(ozgulIsi + i));
    }

    tutanakBasligiYazdir(muhendisAdi, sicilNo, 4, "Isı Sığası");
    printf("Girdiler : V = %.10g m^3\n\n", *V);

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        adYaz(*(malzemeler + i));
        printf(": C = %12.2f J/K\n", *(sonuclar + i));
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("\nEn yüksek : %s (%.2f J/K)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f J/K)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("Yorum     : Hacimsel ısı sığası (ρ·c) yüksek malzemenin sıcaklığını 1 K artırmak daha fazla ısı ister.\n");

    free(sonuclar);
    sonuclar = NULL;
}

void deney5BoycaUzama(const char **malzemeler, const double *uzamaKat,
                      const char *muhendisAdi, const char *sicilNo,
                      const double *L0, const double *deltaT) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı (malloc başarısız)!\n");
        return;
    }

    /* Sonuç dizisine ΔL değeri milimetre (mm) cinsinden yazılır */
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double deltaLM = (*L0) * (*(uzamaKat + i)) * (*deltaT);
        *(sonuclar + i) = deltaLM * 1000.0;
    }

    tutanakBasligiYazdir(muhendisAdi, sicilNo, 5, "Boyca Uzama");
    printf("Girdiler : L0 = %.10g m, ΔT = %.10g °C\n\n", *L0, *deltaT);

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double sonBoyM = (*L0) + (*(sonuclar + i) / 1000.0);
        adYaz(*(malzemeler + i));
        printf(": ΔL = %8.2f mm | L = %.6f m\n", *(sonuclar + i), sonBoyM);
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("\nEn yüksek : %s (%.2f mm)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f mm)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));

    if (*deltaT < 0.0) {
        printf("Yorum     : Sıcaklık düştüğü için çubuklarda kısalma (büzülme) gerçekleşti.\n");
    } else if (*deltaT > 0.0) {
        printf("Yorum     : Uzama katsayısı (α) büyük olan malzeme daha fazla uzadı.\n");
    } else {
        printf("Yorum     : Sıcaklık değişimi olmadığı için boy değişmedi.\n");
    }

    free(sonuclar);
    sonuclar = NULL;
}

void deney6HacimceGenlesme(const char **malzemeler, const double *uzamaKat,
                           const char *muhendisAdi, const char *sicilNo,
                           const double *V0, const double *deltaT) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı (malloc başarısız)!\n");
        return;
    }

    /* Katı izotrop malzemelerde β ≈ 3α; 1 m^3 = 1.000.000 cm^3 */
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double deltaVM3 = (*V0) * (3.0 * (*(uzamaKat + i))) * (*deltaT);
        *(sonuclar + i) = deltaVM3 * 1000000.0;
    }

    tutanakBasligiYazdir(muhendisAdi, sicilNo, 6, "Hacimce Genleşme");
    printf("Girdiler : V0 = %.10g m^3, ΔT = %.10g °C\n\n", *V0, *deltaT);

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        adYaz(*(malzemeler + i));
        printf(": ΔV = %12.2f cm³\n", *(sonuclar + i));
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("\nEn yüksek : %s (%.2f cm³)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f cm³)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));

    if (*deltaT < 0.0) {
        printf("Yorum     : Soğuma nedeniyle malzemelerin hacmi küçüldü (büzülme).\n");
    } else if (*deltaT > 0.0) {
        printf("Yorum     : Isınma nedeniyle hacimsel genleşme (3α) katsayısı büyük malzeme en çok genleşti.\n");
    } else {
        printf("Yorum     : Sıcaklık değişmediği için hacim değişmedi.\n");
    }

    free(sonuclar);
    sonuclar = NULL;
}

void deney7IsiIletimi(const char **malzemeler, const double *iletkenlik,
                      const char *muhendisAdi, const char *sicilNo,
                      const double *A, const double *d,
                      const double *T1, const double *T2) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı (malloc başarısız)!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = ((*(iletkenlik + i)) * (*A) * ((*T1) - (*T2))) / (*d);
    }

    tutanakBasligiYazdir(muhendisAdi, sicilNo, 7, "Isı İletimi (Fourier Yasası)");
    printf("Girdiler : A = %.10g m^2, d = %.10g m, T1 = %.10g °C, T2 = %.10g °C\n\n", *A, *d, *T1, *T2);

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        adYaz(*(malzemeler + i));
        printf(": P = %12.2f W\n", *(sonuclar + i));
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("\nEn yüksek : %s (%.2f W)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f W)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));

    if (*T1 > *T2) {
        printf("Yorum     : Isı T1 tarafından T2 tarafına akar; ısı iletkenliği yüksek metaller (ör. Gümüş) çok daha hızlı iletir.\n");
    } else if (*T1 < *T2) {
        printf("Yorum     : T2 daha sıcak olduğu için ısı ters yönde (T2 -> T1) akar.\n");
    } else {
        printf("Yorum     : İki yüzey arasında sıcaklık farkı olmadığından net ısı akışı yoktur.\n");
    }

    free(sonuclar);
    sonuclar = NULL;
}

void deney8IsiticiSuresi(const char **malzemeler, const double *ozgulIsi,
                         const char *muhendisAdi, const char *sicilNo,
                         const double *m, const double *deltaT, const double *P) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı (malloc başarısız)!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = ((*m) * (*(ozgulIsi + i)) * (*deltaT)) / (*P);
    }

    tutanakBasligiYazdir(muhendisAdi, sicilNo, 8, "Isıtıcı Süresi");
    printf("Girdiler : m = %.10g kg, ΔT = %.10g °C, P = %.10g W\n\n", *m, *deltaT, *P);

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        long toplamSn = (long)(*(sonuclar + i) + 0.5);
        long dk = toplamSn / 60;
        long sn = toplamSn % 60;
        adYaz(*(malzemeler + i));
        printf(": t = %10.2f s (%ld:%02ld dk:sn)\n", *(sonuclar + i), dk, sn);
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    long maxToplamSn = (long)(*(sonuclar + maxIndis) + 0.5);
    long minToplamSn = (long)(*(sonuclar + minIndis) + 0.5);
    printf("\nEn yüksek : %s (%.2f s | %ld:%02ld dk:sn)\n",
           *(malzemeler + maxIndis), *(sonuclar + maxIndis), maxToplamSn / 60, maxToplamSn % 60);
    printf("En düşük  : %s (%.2f s | %ld:%02ld dk:sn)\n",
           *(malzemeler + minIndis), *(sonuclar + minIndis), minToplamSn / 60, minToplamSn % 60);
    printf("Yorum     : Sabit güçte özgül ısısı yüksek malzemenin aynı sıcaklığa ulaşması daha uzun sürer.\n");

    free(sonuclar);
    sonuclar = NULL;
}

void deney9IsilDenge(const char **malzemeler, const double *ozgulIsi,
                     const char *muhendisAdi, const char *sicilNo,
                     const double *m1, const double *T1,
                     const double *m2, const double *T2) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrılamadı (malloc başarısız)!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double pay = (*m1) * (*(ozgulIsi + i)) * (*T1) + (*m2) * C_SU * (*T2);
        double payda = (*m1) * (*(ozgulIsi + i)) + (*m2) * C_SU;
        *(sonuclar + i) = pay / payda;
    }

    tutanakBasligiYazdir(muhendisAdi, sicilNo, 9, "Isıl Denge (Kalorimetre)");
    printf("Girdiler : m1 = %.10g kg, T1 = %.10g °C, m2 = %.10g kg, T2 = %.10g °C (c_su = %.10g J/kg·K)\n\n",
           *m1, *T1, *m2, *T2, C_SU);

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        adYaz(*(malzemeler + i));
        printf(": T_son = %8.2f °C\n", *(sonuclar + i));
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("\nEn yüksek : %s (%.2f °C)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En düşük  : %s (%.2f °C)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));

    if (*T1 > *T2) {
        printf("Yorum     : Malzeme ısı verdi, su ısı aldı.\n");
    } else if (*T1 < *T2) {
        printf("Yorum     : Su ısı verdi, malzeme ısı aldı.\n");
    } else {
        printf("Yorum     : Isı alışverişi olmadı.\n");
    }

    free(sonuclar);
    sonuclar = NULL;
}
