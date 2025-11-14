#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

void menu();
char* fonksiyon();
double calcEpsilon();
void bisection();
double hesapla();
void regulaFalsi();
void newtonRaphson();
void matrisinTersini();
void cholesky();
void gaussSeidal();
void sayisalTurev();
void simpson();
void trapez();
void gregory_newton();

typedef struct Degerler
{
    double x0;
    double x1;
    double x2;
    double y0;
    double y1;
    double y2;
    double epsilon;
    int max_i;
    int kosul;
    double hata;
    double temp;
    int N;
    double h;
}deger;

deger a;


int main()
{
    char* fonk;
    int yontem;
    do{
        menu();
        scanf("%d",&yontem);

        switch(yontem)
        {
        case 1:
            printf("\n---------------------------------\n       BISECTION       \n---------------------------------\n");
            fonk=fonksiyon();
            bisection(fonk);
            break;
        case 2:
            printf("\n---------------------------------\n       REGULA-FALSI       \n---------------------------------\n");
            fonk=fonksiyon();
            regulaFalsi(fonk);

            break;
        case 3:
            printf("\n---------------------------------\n       NEWTON-RAPHSON       \n---------------------------------\n");
            fonk=fonksiyon();
            newtonRaphson(fonk);

            break;
        case 4:
            printf("\n---------------------------------\n       MATRISIN TERSI       \n---------------------------------\n");
            matrisinTersini();


            break;
        case 5:
            printf("\n---------------------------------\n       CHOLESKY       \n---------------------------------\n");
            cholesky();

            break;
        case 6:
            printf("\n---------------------------------\n       GAUSS SEIDAL       \n---------------------------------\n");
            gaussSeidal();

            break;
        case 7:
            printf("\n---------------------------------\n       SAYISAL TUREV       \n---------------------------------\n");
            fonk=fonksiyon();
            sayisalTurev(fonk);


            break;
        case 8:
            printf("\n---------------------------------\n       SIMPSON YONTEMLERI       \n---------------------------------\n");
            fonk=fonksiyon();
            simpson(fonk);

            break;
        case 9:
            printf("\n---------------------------------\n       TRAPEZ YONTEMI       \n---------------------------------\n");
            fonk=fonksiyon();
            trapez(fonk);

            break;
        case 10:
            printf("\n---------------------------------\n       GREGORY-NEWTON       \n---------------------------------\n");
            gregory_newton();


            break;
        case 0: printf("\nProgramdan cikiliyor...\n\n");
            break;
        default: printf("\nGecersiz bir islem girdiniz.\n\n");
            break;

        }
    }while(yontem!=0);

    free(fonk);
    return 0;
}

void menu()
{
    printf("\n\n-------------------------------------\n");
    printf("Uygulamak istediginiz yontemin numarasini giriniz.\n0-Cikis\n1-Bisection Yontemi\n2-Regula-Falsi Yontemi\n3-Newton-Raphson Yontemi\n4-NxNlik bir matrisin tersi\n5-Cholesky (ALU) Yontemi\n6-Gauss Seidal Yontemi\n7-Sayisal Turev\n8-Simpson Yontemi\n9-Trapez Yontemi\n10-Degisken donusumsuz Gregory Newton Enterpolasyonu\n");
    printf("-------------------------------------\nSeciminiz:");
}

char* fonksiyon()
{
    char* fonk=(char*)malloc(100*sizeof(char));
    printf("\nFonksiyonu giriniz:");
    scanf("%s",fonk);
    return fonk;
}

void bisection(char* fonk)
{
    int i=0;
    printf("\nIlk baslangic degeri;");
    scanf("%lf",&a.x0);
    printf("\nIkinci baslangic degeri:");
    scanf("%lf",&a.x1);
    printf("\nMaksimum iterasyon sayisini giriniz:");
    scanf("%d",&a.max_i);
    printf("\nEpsilonu giriniz:");
    scanf("%lf",&a.epsilon);
    printf("\nDurma kosulunu giriniz:(f(x)<=epsilon , type 1    ;;   (end-start)/(2^n)>=epsilon,type 2)");
    scanf("%d",&a.kosul);
    if(hesapla(fonk,a.x0)*hesapla(fonk,a.x1)>0)
    {
        printf("Bu iki deger ile bisection uygulanamaz, goruntu isaretleri ayni.");
        return;
    }
    do
    {
        i++;
        a.temp=a.x2;
        a.x2=(a.x1+a.x0)/2;
        a.y0=hesapla(fonk,a.x0);
        a.y1=hesapla(fonk,a.x1);
        a.y2=hesapla(fonk,a.x2);

        printf("\nstart degeri   : %lf",a.x0);
        printf("\nend degeri     : %lf",a.x1);
        printf("\nortanca deger  : %lf",a.x2);
        printf("\nf(start)       : %lf",a.y0);
        printf("\nf(end)         : %lf",a.y1);
        printf("\nf(mid)         : %lf",a.y2);
        printf("\nIterasyon numarasi :%d\n\n",i);
        if(a.kosul==1 && fabs(a.y2)<=a.epsilon)
        {
            printf("Fonksiyonun koku: %f",a.x2);
            return;
        }
        else if(a.kosul==2 && fabs((a.x2-a.temp)/pow(2,i))<=a.epsilon)
        {
            printf("Fonksiyonun koku: %f",a.x2);
            return;
        }
        if(a.y1*a.y2<0){a.x0=a.x2;}
        else{a.x1=a.x2;}


    }while(i<a.max_i);

    printf("Yetersiz iterasyon acikligi.");
    return;
}

void regulaFalsi(char* fonk)
{
    int i=0;
    printf("\nIlk baslangic degeri;");
    scanf("%lf",&a.x0);
    printf("\nIkinci baslangic degeri:");
    scanf("%lf",&a.x1);
    printf("\nMaksimum iterasyon sayisini giriniz:");
    scanf("%d",&a.max_i);
    printf("\nEpsilonu giriniz:");
    scanf("%lf",&a.epsilon);
    printf("\nDurma kosulunu giriniz:(f(x)<=epsilon , type 1    ;;   |x1-x0|<=epsilon, type 2)");
    scanf("%d",&a.kosul);

    a.y0 = hesapla(fonk, a.x0);
    a.y1 = hesapla(fonk, a.x1);

    do
    {
        i++;
        a.temp = a.x2;

        a.x2 = ((a.x0*a.y1)-(a.x1*a.y0))/(a.y1-a.y0);
        a.y2 = hesapla(fonk, a.x2);

        printf("\nstart degeri        : %lf",a.x0);
        printf("\nend degeri          : %lf",a.x1);
        printf("\nf(start)            : %lf",a.y0);
        printf("\nf(end)              : %lf",a.y1);
        printf("\nRegulaFalsi degeri  : %lf",a.x2);
        printf("\nf(RF)               : %lf",a.y2);
        printf("\nIterasyon numarasi  :%d\n\n",i);

        if(a.kosul==1 && fabs(a.y2)<=a.epsilon)
        {
            printf("Fonksiyonun koku: %f",a.x2);
            return;
        }
        else if(a.kosul==2 && fabs(a.x1-a.x0)/pow(2,i)<=a.epsilon)
        {
            printf("Fonksiyonun koku: %f",a.x2);
            return;
        }

        if(a.y1*a.y2<0)
        {
            a.x0 = a.x2;
            a.y0 = a.y2;
        }
        else
        {
            a.x1 = a.x2;
            a.y1 = a.y2;
        }

    } while(i < a.max_i);

    printf("Yetersiz iterasyon acikligi.");
    return;
}

void newtonRaphson(char* fonk)
{
    int i=0;
    printf("\n\nBaslangic degerinizi giriniz:");
    scanf("%lf",&a.x0);
    printf("\nMaksimum iterasyon sayisini giriniz:");
    scanf("%d",&a.max_i);
    printf("\nEpsilonu giriniz:");
    scanf("%lf",&a.epsilon);
    printf("\nDurma kosulunu giriniz:(f(x)<=epsilon , type 1    ;;   |x1-x0|<=epsilon, type 2)\nSeciminiz:");
    scanf("%d",&a.kosul);

    a.y0=hesapla(fonk,a.x0);
    do
    {
        i++;
        a.y0=hesapla(fonk,a.x0);
        printf("\n\nf(x0)             :%lf",a.y0);
        double diffdiv=(hesapla(fonk,a.x0+0.001)-hesapla(fonk,a.x0-0.001))/0.002;//f'(x)
        a.x1=a.x0-(hesapla(fonk,a.x0)/diffdiv);
        printf("\nx1                  :%lf",a.x1);
        a.y1=hesapla(fonk,a.x1);
        printf("\nf(x1)               :%lf",a.y1);
        printf("\nIterasyon Numarasi  :%d",i);


                if(a.kosul==1 && fabs(a.y1)<=a.epsilon)
        {
            printf("Fonksiyonun koku: %f",a.x1);
            return;
        }
        else if(a.kosul==2 && fabs(a.x1-a.x0)/pow(2,i)<=a.epsilon)
        {
            printf("Fonksiyonun koku: %f",a.x1);
            return;
        }
        a.x0=a.x1;
    }while(i<a.max_i);
    printf("Yetersiz iterasyon acikligi.");
    return;
}

void matrisinTersini() {
    int N, i, j, k;
    float **A, **I, temp;

    printf("Tersi alinacak olan kare matrisin boyutunu giriniz: ");
    scanf("%d", &N);

    A = (float **)malloc(N * sizeof(float *));
    I = (float **)malloc(N * sizeof(float *));
    for (i = 0; i < N; i++)
    {
        A[i] = (float *)malloc(N * sizeof(float));
        I[i] = (float *)malloc(N * sizeof(float));
    }

    printf("Matrisi giriniz:\n");
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
        {
            printf("A[%d][%d]: ",i+1,j+1);
            scanf("%f", &A[i][j]);
        }
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            I[i][j] = (i == j) ? 1.0 : 0.0;

    for (k = 0; k < N; k++)
        {

        if (A[k][k] == 0.0) {
            printf("Sıfır pivot tespit edildi. Islem durduruldu.\n");
            return;
        }

        temp = A[k][k];
        for (j = 0; j < N; j++) {
            A[k][j] /= temp;
            I[k][j] /= temp;
        }

        for (i = 0; i < N; i++) {
            if (i != k) {
                temp = A[i][k];
                for (j = 0; j < N; j++) {
                    A[i][j] -= A[k][j] * temp;
                    I[i][j] -= I[k][j] * temp;
                }
            }
        }
    }


    printf("\nMatrisin tersi:\n\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++)
            printf("%8.4f ", I[i][j]);
        printf("\n");
    }

    for (i = 0; i < N; i++) {
        free(A[i]);
        free(I[i]);
    }
    free(A);
    free(I);
}

void cholesky()
{

    float **matris,**L;
    int i,j,k;

    printf("Kare matrisin boyutunu giriniz:");
    scanf("%d",&a.N);

    matris=(float **)malloc(a.N*sizeof(float *));
    for(i=0;i<a.N;i++)
        matris[i]=(float *)malloc(a.N*sizeof(float));

    L=(float **)malloc(a.N*sizeof(float *));
    for(i=0;i<a.N;i++)
        L[i]=(float *)malloc(a.N*sizeof(float));

    printf("Matrisi giriniz:");
    for(i=0;i<a.N;i++)
        for(j=0;j<a.N;j++)
        {
            printf("A[%d][%d]: ",i+1,j+1);
            scanf("%f",&matris[i][j]);
        }

    for (i = 0; i < a.N; i++)
    {
        for (int j = 0; j < a.N; j++)
        {
            L[i][j] = 0;
        }
    }
    for (i = 0; i < a.N; i++)
    {
        for (j = 0; j <= i; j++)
        {
            int sum = 0;

            if (j == i)
            {
                for (k = 0; k < j; k++)
                    sum += pow(L[j][k], 2);
                L[j][j] = sqrt(matris[j][j] - sum);
            }
            else
            {
                for (k = 0; k < j; k++)
                    sum += (L[i][k] * L[j][k]);
                L[i][j] = (matris[i][j] - sum) / L[j][j];
            }
        }
    }
    for (int i = 0; i < a.N; i++)
    {
        for (int j = 0; j < a.N; j++)
            printf("%f ", L[i][j]);
        printf("\n");
    }
    printf("\n");

    for (int i = 0; i < a.N; i++)
    {
        for (int j = 0; j < a.N; j++)
            printf("%f ", L[j][i]);
        printf("\n");
    }
}

void sayisalTurev(char* fonk)
{
    printf("\n\nTurevi istenen noktayi giriniz:");
    scanf("%lf",&a.x0);
    printf("\nSayisal turev icin gerekli olan fark degerini(h) giriniz:");
    scanf("%lf",&a.h);
    a.y0=(hesapla(fonk,(a.x0+a.h/2))-hesapla(fonk,(a.x0-a.h/2)))/a.h;
    a.y1=(hesapla(fonk,(a.x0+a.h))-hesapla(fonk,(a.x0)))/a.h;
    a.y2=(hesapla(fonk,(a.x0))-hesapla(fonk,(a.x0-a.h)))/a.h;
    printf("\n\nBu noktada h degerine gore fonksiyonun;");
    printf("\n    Merkezi Turev Degeri: %lf",a.y0);
    printf("\n  Ileri Turev Degeri: %lf",a.y1);
    printf("\n  Geri Turev Degeri: %lf",a.y2);
}

void simpson(char* fonk)
{
    int i;
    double sum=0;
    printf("Simpson metodu baslangic degerini giriniz");
    scanf("%lf",&a.x0);
    printf("Simpson metodu bitis degerini giriniz");
    scanf("%lf",&a.x1);
    printf("N degerini giriniz");
    scanf("%d",&a.N);
    a.h=(a.x1-a.x0)/(2*a.N);

    printf("\n\n----- SIMPSON 1/3 -----");

    for(i=0;i<=a.N*2;i++)
    {
        if(i==2*a.N)
        {
            sum+=hesapla(fonk,a.x1);
        }
        else if(i==0)
        {
            sum+=hesapla(fonk,a.x0);
        }
        else
        {
            if(i%2==1)
            {
                sum+= 4*hesapla(fonk,a.x0+i*a.h);
            }
            else
            {
                sum+= 2*hesapla(fonk,a.x0+i*a.h);
            }
        }
    }
    printf("Verilen degerlere gore simpson 1/3 degeri:%lf",sum*(a.x1-a.x0)/(a.N*6));

    printf("\n\n----- SIMPSON 3/8 -----");
    sum=0;
    a.h=(a.x1-a.x0)/(a.N*3);
    for(i=0;i<=a.N*3;i++)
    {
        if(i==3*a.N)
        {
            sum+=hesapla(fonk,a.x1);
        }
        else if(i==0)
        {
            sum+=hesapla(fonk,a.x0);
        }
        else
        {
            if(i%3==0)
            {
                sum+= 2*hesapla(fonk,a.x0+i*a.h);
            }
            else
            {
                sum+= 3*hesapla(fonk,a.x0+i*a.h);
            }
        }
    }
    printf("Verilen degerlere gore simpson 3/8 degeri:%lf",sum*3*a.h/8);

}

void trapez(char* fonk)
{
    int i=0;
    double sum = 0;
    printf("Trapez integral baslangic degerini giriniz");
    scanf("%lf",&a.x0);
    printf("Trapez integral bitis degerini giriniz");
    scanf("%lf",&a.x1);
    printf("Trapez kurali icin N sayisi giriniz:");
    scanf("%d",&a.N);
    a.h=(a.x1-a.x0)/a.N;
    for(i=0;i<=a.N;i++)
    {
        a.x2=a.x0+a.h*i;
        if(i==0)
        {
            sum+=hesapla(fonk,a.x0);
        }
        else if(i==a.N)
        {
            sum+=hesapla(fonk,a.x1);
        }
        else
        {
            sum+=2*hesapla(fonk,a.x2);
        }
    }
    printf("Trapez metoduna gore integralin sonucu: %lf",sum*a.h/2);
}

void gaussSeidal()
{
    int n, i, j, iter;
    float **A, *b, *x, *x_old, sum;

    printf("Denklem sayisini giriniz: ");
    scanf("%d", &n);

    A = (float **)malloc(n * sizeof(float *));
    for(i = 0; i < n; i++)
        A[i] = (float *)malloc(n * sizeof(float));

    b = (float *)malloc(n * sizeof(float));
    x = (float *)malloc(n * sizeof(float));
    x_old = (float *)malloc(n * sizeof(float));

    printf("Katsayilari giriniz (A matrisi):\n");
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            printf("A[%d][%d]: ", i+1, j+1);
            scanf("%f", &A[i][j]);
        }
    }

    printf("Sabit terimleri giriniz (b vektoru):\n");
    for(i = 0; i < n; i++) {
        printf("b[%d]: ", i+1);
        scanf("%f", &b[i]);
    }

    printf("Baslangic degerlerini giriniz (x):\n");
    for(i = 0; i < n; i++) {
        printf("x[%d]: ", i+1);
        scanf("%f", &x[i]);
    }

    printf("Epsilonu giriniz: ");
    scanf("%lf", &a.epsilon);

    printf("Maksimum iterasyon sayisini giriniz: ");
    scanf("%d", &a.max_i);

    for(iter = 1; iter <= a.max_i; iter++)
    {
        for(i = 0; i < n; i++)
            x_old[i] = x[i];

        for(i = 0; i < n; i++) {
            sum = b[i];
            for(j = 0; j < n; j++) {
                if(j != i)
                    sum -= A[i][j] * x[j];
            }
            x[i] = sum / A[i][i];
        }

        int converged = 1;
        for(i = 0; i < n; i++)
        {
            if(fabs(x[i] - x_old[i]) > a.epsilon) {
                converged = 0;
                break;
            }
        }

        printf("\n%d. iterasyon:\n", iter);
        for(i = 0; i < n; i++)
            printf("x[%d] = %.6f\n", i+1, x[i]);

        if(converged)
        {
            printf("\nCozum istenen hata toleransina ulasti.\n");
            break;
        }
    }

    if(iter > a.max_i)
    {
        printf("\nMaksimum iterasyon sayisina ulasildi.\n");
    }

    printf("\nSonuclar:\n");
    for(i = 0; i < n; i++)
        printf("x[%d] = %.6f\n", i+1, x[i]);

    for(i = 0; i < n; i++)
    free(A[i]);
    free(A);
    free(b);
    free(x);
    free(x_old);
}

double faktoriyel(int n)
{
    double sonuc = 1.0;
    for (int i = 2; i <= n; i++) {
        sonuc *= i;
    }
    return sonuc;
}

void ileriFarklariHesapla(double *y, double **farkTablosu, int n)
{
    for (int i = 0; i < n; i++) {
        farkTablosu[i][0] = y[i];
    }

    for (int j = 1; j < n; j++) {
        for (int i = 0; i < n - j; i++) {
            farkTablosu[i][j] = farkTablosu[i + 1][j - 1] - farkTablosu[i][j - 1];
        }
    }
}

double ileriInterpolasyon(double x, double x0, double h, double **farkTablosu, int n)
{
    double u = (x - x0) / h;
    double toplam = farkTablosu[0][0];
    double u_terim = 1.0;

    for (int i = 1; i < n; i++) {
        u_terim *= (u - i + 1) / i;
        toplam += u_terim * farkTablosu[0][i];
    }

    return toplam;
}

void gregory_newton()
{
    int n;
    double x, x0, h;

    printf("Veri sayisini giriniz: ");
    scanf("%d", &n);

    double *x_degerleri = (double *)malloc(n * sizeof(double));
    double *y_degerleri = (double *)malloc(n * sizeof(double));

    double **farkTablosu = (double **)malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++) {
        farkTablosu[i] = (double *)calloc(n, sizeof(double));
    }

    printf("x0 (ilk x degeri) giriniz: ");
    scanf("%lf", &x0);

    printf("Adim buyuklugunu (h) giriniz: ");
    scanf("%lf", &h);

    for (int i = 0; i < n; i++) {
        x_degerleri[i] = x0 + i * h;
    }

    printf("y degerlerini giriniz:\n");
    for (int i = 0; i < n; i++) {
        printf("y[%.2f] = ", x_degerleri[i]);
        scanf("%lf", &y_degerleri[i]);
    }

    ileriFarklariHesapla(y_degerleri, farkTablosu, n);

    printf("\nIleri Fark Tablosu:\n");
    printf("x\t\ty\t\t");
    for (int i = 1; i < n; i++) {
        printf("Delta^%d\t\t", i);
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%.4f\t\t", x_degerleri[i]);
        for (int j = 0; j < n - i; j++) {
            printf("%.4f\t\t", farkTablosu[i][j]);
        }
        printf("\n");
    }

    printf("\nInterpolasyon icin x degerini girin: ");
    scanf("%lf", &x);

    double sonuc;
    sonuc = ileriInterpolasyon(x, x0, h, farkTablosu, n);
    printf("x = %.4f icin interpolasyon sonucu: %.6f\n", x, sonuc);

    // Bellegi serbest birak
    free(x_degerleri);
    free(y_degerleri);
    for (int i = 0; i < n; i++) {
        free(farkTablosu[i]);
    }
    free(farkTablosu);
}


//HESAPLAMA KISMIDIR ---------------------------------------------------------------------
#define STACK_BOYUTU 100
#define EN_FAZLA_TOK 50
typedef struct
{
    double veriler[STACK_BOYUTU];
    int tepe;
} Stack;

void yigin_baslat(Stack *s)
{
    s->tepe = -1;
}

int bos_mu(Stack *s)
{
    return s->tepe == -1;
}

int dolu_mu(Stack *s)
{
    return s->tepe == STACK_BOYUTU - 1;
}

void ekle(Stack *s, double deger)
{
    if (dolu_mu(s)) {
        printf("Stack dolu!\n");
        exit(1);
    }
    s->veriler[++(s->tepe)] = deger;
}

double cikar(Stack *s)
{
    if (bos_mu(s)) {
        printf("Stack bos!\n");
        exit(1);
    }
    return s->veriler[(s->tepe)--];
}

double bak(Stack *s)
{
    if (bos_mu(s)) {
        printf("Stack bos!\n");
        exit(1);
    }
    return s->veriler[s->tepe];
}

int oncelik(char islem)
{
    switch(islem) {
        case '+': case '-': return 1;
        case '*': case '/': return 2;
        case '^': return 3;
        default: return 0;
    }
}

double fonksiyon_uygula(const char *fonk, double arguman)
{
    if (strcmp(fonk, "sin") == 0) return sin(arguman);
    if (strcmp(fonk, "cos") == 0) return cos(arguman);
    if (strcmp(fonk, "tan") == 0) return tan(arguman);
    if (strcmp(fonk, "cot") == 0) return 1/tan(arguman);
    if (strcmp(fonk, "sec") == 0) return 1/cos(arguman);
    if (strcmp(fonk, "csc") == 0) return 1/sin(arguman);
    if (strcmp(fonk, "arcsin") == 0) return asin(arguman);
    if (strcmp(fonk, "arccos") == 0) return acos(arguman);
    if (strcmp(fonk, "arctan") == 0) return atan(arguman);
    if (strcmp(fonk, "arccot") == 0) return 1/atan(arguman);
    if (strcmp(fonk, "arcsec") == 0) return 1/acos(arguman);
    if (strcmp(fonk, "arccsc") == 0) return 1/asin(arguman);
    if (strcmp(fonk, "log") == 0) return log10(arguman);
    if (strcmp(fonk, "ln") == 0) return log(arguman);

    printf("Bilinmeyen fonksiyon: %s\n", fonk);
    exit(1);
}

double islem_uygula(double a, double b, char islem)
{
    switch(islem) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        case '^': return pow(a, b);
        default:
            printf("Bilinmeyen islem: %c\n", islem);
            exit(1);
    }
}

double ifade_degerlendir(const char *ifade,double x)
{
    Stack sayilar;
    Stack islemler;
    yigin_baslat(&sayilar);
    yigin_baslat(&islemler);

    int i = 0;
    while (ifade[i] != '\0') {
        if (ifade[i] == ' ') {
            i++;
        } else if (ifade[i] == '(') {
            ekle(&islemler, (double)'(');
            i++;
        } else if (isdigit(ifade[i]) || ifade[i] == '.') {
            char sayi_str[EN_FAZLA_TOK];
            int j = 0;
            while (isdigit(ifade[i]) || ifade[i] == '.') {
                sayi_str[j++] = ifade[i++];
            }
            sayi_str[j] = '\0';
            ekle(&sayilar, atof(sayi_str));
        } else if (isalpha(ifade[i])) {
            char etiket[EN_FAZLA_TOK];
            int j = 0;
            while (isalpha(ifade[i])) {
                etiket[j++] = ifade[i++];
            }
            etiket[j] = '\0';

            if (strcmp(etiket, "pi") == 0) {
                ekle(&sayilar, M_PI);
            } else if (strcmp(etiket, "e") == 0) {
                ekle(&sayilar, M_E);
            } else if (strcmp(etiket, "x") == 0) {
                ekle(&sayilar, x);
            } else {
                if (ifade[i] != '(') {
                    printf("Fonksiyon cagrisinda parantez gerekir\n");
                    exit(1);
                }
                i++;
                char arg_ifade[EN_FAZLA_TOK];
                int k = 0, parantez_say = 1;
                while (parantez_say > 0 && ifade[i] != '\0') {
                    if (ifade[i] == '(') parantez_say++;
                    else if (ifade[i] == ')') parantez_say--;

                    if (parantez_say > 0) {
                        arg_ifade[k++] = ifade[i];
                    }
                    i++;
                }
                arg_ifade[k] = '\0';

                double arg = ifade_degerlendir(arg_ifade,x);
                ekle(&sayilar, fonksiyon_uygula(etiket, arg));
            }
        } else if (ifade[i] == ')') {
            while (!bos_mu(&islemler) && bak(&islemler) != '(') {
                double s2 = cikar(&sayilar);
                double s1 = cikar(&sayilar);
                char islem = (char)cikar(&islemler);
                ekle(&sayilar, islem_uygula(s1, s2, islem));
            }
            if (!bos_mu(&islemler)) {
                cikar(&islemler);
            }
            i++;
        } else if (strchr("+-*/^", ifade[i])) {
            while (!bos_mu(&islemler) && oncelik((char)bak(&islemler)) >= oncelik(ifade[i])) {
                double s2 = cikar(&sayilar);
                double s1 = cikar(&sayilar);
                char islem = (char)cikar(&islemler);
                ekle(&sayilar, islem_uygula(s1, s2, islem));
            }
            ekle(&islemler, (double)ifade[i]);
            i++;
        } else {
            printf("Gecersiz karakter: %c\n", ifade[i]);
            exit(1);
        }
    }

    while (!bos_mu(&islemler)) {
        double s2 = cikar(&sayilar);
        double s1 = cikar(&sayilar);
        char islem = (char)cikar(&islemler);
        ekle(&sayilar, islem_uygula(s1, s2, islem));
    }

    return cikar(&sayilar);
}

double hesapla(char* fonk,double x)
{




    fonk[strcspn(fonk, "\n")] = '\0';
    double sonuc = ifade_degerlendir(fonk,x);
    return sonuc;
}
