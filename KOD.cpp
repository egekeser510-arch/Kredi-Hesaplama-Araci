#include <stdio.h>

int main() {
    double krediTutari, faizOraniYillik;
    int vade, baslangicYil, baslangicAy, baslangicGun;

    FILE *dosya = fopen("kredi_tablosu.txt", "w");
    if (dosya == NULL) {
        printf("Dosya olusturulamadi!\n");
        return 1;
    }

    do {
        printf("Tutar girin: ");
        scanf("%lf", &krediTutari);
        if (krediTutari <= 0) {
            printf("Hata: Tutar sifirdan buyuk olmalidir.\n");
        }
    } while (krediTutari <= 0);

    do {
        printf("Vade gir: ");
        scanf("%d", &vade);
        if (vade <= 0) {
            printf("Hata: Vade sifirdan buyuk olmalidir.\n");
        }
    } while (vade <= 0);

    do {
        printf("Faiz orani (%%): ");
        scanf("%lf", &faizOraniYillik);
        if (faizOraniYillik < 0) {
            printf("Hata: Faiz negatif olamaz.\n");
        }
    } while (faizOraniYillik < 0);

    printf("Tarih gir (yil ay gun): ");
    scanf("%d %d %d", &baslangicYil, &baslangicAy, &baslangicGun);

    double faizOraniAylik = faizOraniYillik / 12.0 / 10.0;
    double aylikAnapara = krediTutari / vade;
    double toplamAnapara = 0, toplamFaiz = 0, toplamTaksit = 0;
    double kalanBorc = krediTutari;

    const char *cizgi = "+--------+--------------+--------------+-----------+-----------+-----------+\n";
    const char *baslik = "| Taksit | Guncel Tarih | Son Odeme    | Anapara   | Faiz      | Toplam    |\n";

    printf("\n%s", cizgi);
    printf("%s", baslik);
    printf("%s", cizgi);
    fprintf(dosya, "\n%s", cizgi);
    fprintf(dosya, "%s", baslik);
    fprintf(dosya, "%s", cizgi);

    int yil = baslangicYil, ay = baslangicAy, gun = baslangicGun;

    for (int taksit = 1; taksit <= vade; taksit++) {
        double faiz = kalanBorc * faizOraniAylik;
        double toplam = aylikAnapara + faiz;
        toplamAnapara += aylikAnapara;
        toplamFaiz += faiz;
        toplamTaksit += toplam;

        int guncelGun = gun;
        int guncelAy = ay;
        int guncelYil = yil;
        int sonOdemeGun = gun;
        int sonOdemeAy = ay + 1;
        int sonOdemeYil = yil;
        if (sonOdemeAy > 12) {
            sonOdemeAy = 1;
            sonOdemeYil++;
        }

        printf("| %-6d | %02d-%02d-%04d   | %02d-%02d-%04d   | %-9.2f | %-9.2f | %-9.2f |\n",
        taksit, guncelGun, guncelAy, guncelYil,sonOdemeGun, sonOdemeAy, sonOdemeYil,aylikAnapara, faiz, toplam);

        fprintf(dosya, "| %-6d | %02d-%02d-%04d   | %02d-%02d-%04d   | %-9.2f | %-9.2f | %-9.2f |\n",
        taksit, guncelGun, guncelAy, guncelYil,sonOdemeGun, sonOdemeAy, sonOdemeYil,aylikAnapara, faiz, toplam);

        kalanBorc -= aylikAnapara;

        ay++;
        if (ay > 12) {
            ay = 1;
            yil++;
        }
    }
getchar();
    printf("%s", cizgi);
    fprintf(dosya, "%s", cizgi);

    printf("\n==== TOPLAM BILGILERI ====\n");
    printf("Anapara   : %.2f TL\n", toplamAnapara);
    printf("Faiz      : %.2f TL\n", toplamFaiz);
    printf("Odeme     : %.2f TL\n", toplamTaksit);

    fprintf(dosya, "\n==== TOPLAM BILGILERI ====\n");
    fprintf(dosya, "Anapara   : %.2f TL\n", toplamAnapara);
    fprintf(dosya, "Faiz      : %.2f TL\n", toplamFaiz);
    fprintf(dosya, "Odeme     : %.2f TL\n", toplamTaksit);

    fclose(dosya);

    printf("\nKredi tablosu 'kredi_tablosu.txt' dosyasina da yazdirildi.\n");

    getchar();
    return 0;
}

