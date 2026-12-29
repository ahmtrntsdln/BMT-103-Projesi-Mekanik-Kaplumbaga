#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SATIR 20     /* Programa SATIR gördüğünde 20, SUTUN gördüğünde 50 değrini almasını söylüyoruz */
#define SUTUN 50

struct hayvan{
    int satir;
    int sutun;
    int kalem;
    int yon;
};
void ayristir (int *k1, int* k2, char *kmt);                      // Fonksiyon prototiplerimiz.
void gez (struct hayvan *t, char o[SATIR][SUTUN], int k1, int k2);
void yaz(char o[SATIR][SUTUN]);

int main(void) {
    int komut1, komut2;
    char oda[SATIR][SUTUN];
        for (int i =0; i<SATIR; i++ ) {
            for (int j=0; j<SUTUN; j++ ) {
                oda[i][j]= ' ';     //char tablomuzdaki her bir hücreyi boşluk ' ' karakteri ile dolduruyoruz.
            }
        }
    char komut[20];               // Komutları saklayacağımız karakter dizimiz
    FILE *kaynak;                //Dosya akışını işaret eden bir pointer tanımlıyoruz
    struct hayvan kamplumbaga = {0,0,1,0}; //Kitaptaki başlangıç değerleri

    kaynak = fopen("kaynak.txt","r"); // Tanımladığımız akış pointerının hangi dosyaya atanacağını, ve hangi modda akışa alınacağını söylüyoruz.
    if (kaynak == NULL) {                           // Dosya akışının başarılı olup olmadığını sorguluyoruz.
        printf("Dosya Acilamadi\n");
        return 1;                                  // Akış başarılı olmazsa 1 hatası ile dönerek programı sonlandırmasını söylüyoruz.
    }

    while (fscanf(kaynak,"%19s",komut)==1) {    // Kaynak dosyamızda dosyanın sonuna kadar her bir; boşluk, satır sonuna kadar bir eleman olarak okumamızı söylüyor.
        ayristir(&komut1,&komut2,komut);
        gez(&kamplumbaga,oda,komut1,komut2); // Kaynak dosyamızda kamplumbağanın en son kaldığı yeri belirlemek istiyoruz.
    }

    oda[kamplumbaga.satir][kamplumbaga.sutun]='*'; // Kamplumbaganın kaynak.txt dosyamızda kaldığı son yerdeki hücreyi * ile işaretlemek istiyoruz.

    yaz(oda);         //

    fclose(kaynak);  // Dosyamızın kaynak tüketmemesi için program bitmeden kapatıyoruz.

    return 0;
}
void ayristir (int *k1, int *k2, char *kmt) {  //
    char *virgul=strchr(kmt,',');   // Burada virgül bulunan ilk konumu bulur ve adresini pointera aktarır.
    if (virgul != NULL) {           // Virgül bulunmazsa strchr NULL dönderir => if bloğu atlanır.
        *virgul='\0';               // Virgülün yerine string sonu koyarak metni sol ve sağ parçaya ayırır.
                                    // atoi : Sayısal karakterlerden oluşan string'i integer değere dönüştürür.
        *k1=atoi(kmt);              // Ayrılan sol satırı sayıya çevirip k1'e atar.
        *k2=atoi(virgul+1);    // Ayrılan sağ satırı sayıya çevirip  k2'ye atar. (+1 virgülden sonraki nesnenin adresidir yani sağ satırın)
    }
    else {
        *k1 = atoi(kmt);
        *k2 = 0;
    }


}

void gez (struct hayvan *t, char o[SATIR][SUTUN], int k1, int k2) {
    switch (k1) {
        case 1: t->kalem = 1; break;
        case 2: t->kalem = 2; break;
        case 3: t->yon = 3; break;
        case 4: t->yon = 4; break;
        case 5: t->yon = 5; break;
        case 6: t->yon = 6; break;
        case 7:
            for (int i =0; i<k2; i++ ) {
                if(t->yon == 3) t->sutun++;
                if (t->yon == 4) t->sutun--;
                if (t->yon == 5) t->satir--;
                if (t->yon == 6) t->satir++;
                if (t->satir < 0) t->satir = 0;
                if (t->sutun < 0) t->sutun = 0;
                if (t->satir >= SATIR) t->satir = SATIR-1;
                if (t->sutun >= SUTUN) t->sutun = SUTUN-1;
                if (t->kalem == 1) {
                    if (t->yon == 3 || t->yon == 4 ) // Yatay hareketinde '-' işareti çizdirir.
                        o[t->satir][t->sutun]='-';

                    else if (t->yon == 5 || t->yon == 6 ) //Düşey hareketinde '|' işareti çizdirir.
                        o[t->satir][t->sutun]='|';
                }
            }
        break;
    }
}

void yaz(char o[SATIR][SUTUN]) {
    FILE *cizimdosyasi = fopen("cizimdosyasi.txt","w"); // Yeni çizim dosyası oluşturmaya ve akış başlatmaya çalışır.
    if (cizimdosyasi == NULL) {
        printf("Cizdirme Dosya Acilamadi!\n");
        return;
    }
    for (int i =0; i<SATIR; i++ ) {
        for (int j=0; j<SUTUN; j++ ) {
            putchar (o[i][j]);            //KONSOLA YAZDIRIR.
            fputc (o[i][j],cizimdosyasi); //Dosyamıza yazdırır.
        }
        putchar('\n');
        fputc('\n',cizimdosyasi); //Her satırın sonunda bir alt satıra geçiriyor. Eleman seçimi için kritik bir ek.
    }
   fclose(cizimdosyasi);
    printf("Cizim Islemi Tamamlandı\n");
}

