#include <stdio.h>
#include <stdlib.h>//header file pre dynamicku alokaciu a ine
#include <conio.h> //header file pre funkciu getch(), funguje len na windows
#include <time.h> //header file pre generovanie nahodnych hodnot

/*
6. Zadanie:
Rieste problem, ktory umozni pouzivatelovi zadat prvky stvorcovej matice A.
Potom vypocita priemer z prvkov na diagonale, priemer z prvkov pod diagonalou a priemer z prvkov nad diagonalou.
Prvky matice su realne cisla a program vytvorte tak, aby rozmer matice bolo mozne jednoducho menit.
*/

//Program som upravil tak, aby bolo mozne zadat aj maticu, ktora nie je stvorcova, pre hromadnost


//Funkcia pre bezpecne nacitanie rozmeru
int getInputRozmer();

//Funkcia pre bezpecne nacitanie hodnoty double
double getInputDouble();

//Funkcia pre alokaciu dynamickeho 2D pola
double** alokujMaticu(int rozmerRiadky, int rozmerStlpce);

//Funkcia pre dealokaciu dynamickeho 2D pola
double** dealokujMaticu(double** matica, int rozmerRiadky);

//Funkcia pre zadanie matice
void zadajMaticu(double** matica, int rozmerRiadky, int rozmerStlpce);

//Funkcia pre generovanie nahodnej matice
void generujMaticu(double** matica, int rozmerRiadky, int rozmerStlpce);

//Funkcia pre vypis matice
void vypisMaticu(double** matica, int rozmerRiadky, int rozmerStlpce);

//Funkcia pre vypocitanie priemeru na diagonale
double priemerDiagonaly (double** matica, int rozmerRiadky, int rozmerStlpce);

//Funkcia pre scitanie priemeru cisel pod diagonalou
double priemerPodDiagonalou (double** matica, int rozmerRiadky, int rozmerStlpce);

//Funkcia pre scitanie priemeru cisel nad diagonalou
double priemerNadDiagonalou (double** matica, int rozmerRiadky, int rozmerStlpce);

//Funkcia pre zapis matice do binarneho suboru
int maticaDoBinSuboru(double** matica, int rozmerRiadky, int rozmerStlpce, char* subor);

//Funkcia pre citanie matice z binarneho suboru
double** maticaZBinSuboru(int* rozmerRiadky, int* rozmerStlpce, char* subor);

int main()
{
    int rozmerRiadky, rozmerStlpce; //deklaracia premennych
    double** matica = NULL; //nastavenie pointeru na NULL pre bezpecnost
    while (1) //cyklus pre opatovne pouzitie programu, aby sa program nahle neskoncil
    {
        //UI Menu
        puts("Kliknite \'1\' pre zadanie matice rucne\n");
        puts("Kliknite \'2\' pre vygenerovanie nahodnej matice\n");
        puts("Kliknite \'3\' pre vypis matice zo suboru\n");

        int c;
        do
        {
            c = getch(); //funkcia getch() pre lepsi zazitok UI, aby zadavany znak nebol vidno
        }
        while (c != '1' && c != '2' && c != '3'); //pouzivatel moze zadat iba '1', '2' alebo '3'

        switch (c) //
        {
        case '1'://Ak pouzivatel zada '1', vybral si zadat maticu rucne
            puts("Prvy rozmer:");
            rozmerRiadky = getInputRozmer(); //zadavanie rozmerov
            puts("\nDruhy rozmer:");
            rozmerStlpce = getInputRozmer();

            matica = alokujMaticu (rozmerRiadky, rozmerStlpce); //volanie funkcie pre alokaciu pamate,
            if (matica == NULL)                                 //pointer matica bude ukazovat na adresu alokovanej pamate
            {
                return 1; //ak sa nepodarila alokacia, program konci
            }

            zadajMaticu(matica, rozmerRiadky, rozmerStlpce); //vyvolanie funkcie pre zapis matice

            puts("Chcete zapisat maticu aj do suboru?"); //Zadana matica moze byt vlozena do bin suboru
            puts("Kliknite \'1\' ak ANO");
            puts("Kliknite \'2\' ak NIE");
            do
            {
                c = getch();
            }
            while (c != '1' && c != '2');//uzivatel klikne '1' pre ano, '2' pre nie (zapis do suboru)
            if (c == '1')
                if (maticaDoBinSuboru(matica, rozmerRiadky, rozmerStlpce, "matica.bin") != 0)//volanie funkcie pre zapis do suboru.
                {
                    //ak nastala chyba pri zapise do suboru
                    puts("V zapisovani do suboru nastala chyba!");                           //funkcia vrati hodnotu 0 a subor sa ukonci
                    matica = dealokujMaticu(matica, rozmerRiadky);
                    return 1;
                }

            break;
        case '2': //Pouzivatel si vybral generovanie nahodnych hodnot
            puts("Prvy rozmer:");
            rozmerRiadky = getInputRozmer(); //zadanie rozmeru matice
            puts("\nDruhy rozmer:");
            rozmerStlpce = getInputRozmer();

            matica = alokujMaticu (rozmerRiadky, rozmerStlpce); //alokacia matice
            if (matica == NULL)
            {
                return 1;
            }
            generujMaticu(matica, rozmerRiadky, rozmerStlpce); //volanie funkcie pre generaciu matice

            puts("\nChcete zapisat maticu aj do suboru?");  //moznost zapisat maticu do suboru
            puts("Kliknite \'1\' ak ANO");
            puts("Kliknite \'2\' ak NIE");
            do
            {
                c = getch();
            }
            while (c != '1' && c != '2');  //uzivatel klikne '1' pre ano, '2' pre nie (zapis do suboru)
            if (c == '1')
                if (maticaDoBinSuboru(matica, rozmerRiadky, rozmerStlpce, "matica.bin") != 0) //volanie funkcie zapisu matice do suboru
                {
                    puts("V zapisovani do suboru nastala chyba!");
                    matica = dealokujMaticu(matica, rozmerRiadky); //to iste ako predtym
                }

            break;
        case '3':  //Pouzivatel si vybral pouzitie matice z bin suboru
            matica = maticaZBinSuboru(&rozmerRiadky, &rozmerStlpce, "matica.bin"); //volanie funkcie pre citanie matice zo suboru
            if (matica == NULL)   //Ak citanie zo suboru prebehlo uspesne, pointer matica obsahuje adresu alokovanej matice,
            {
                //ak nie, tak program zacina znova
                puts("V citani zo suboru nastala chyba!\n\n");
            }

            break;
        default:
            puts("V programe nastala chyba!"); //Default case switchu (aj ked je to nedosiahnutelny kod) pre udrzanie best practice
            return 1;
        }
        if(matica == NULL) {
            continue;
        }
        //vyvolanie funkcie pre vypis matice, vypisu sa len matice s rozmerom mensim ako 16
        vypisMaticu(matica, rozmerRiadky, rozmerStlpce);

        //Ukladanie priemerov matice do hodnot pomocou volani funkcii kvoli modifikovatelnosti
        double priemerDiag = priemerDiagonaly(matica, rozmerRiadky, rozmerStlpce);
        double priemerNadDiag = priemerNadDiagonalou(matica, rozmerRiadky, rozmerStlpce);
        double priemerPodDiag = priemerPodDiagonalou(matica, rozmerRiadky, rozmerStlpce);

        printf("\nPriemer diagonaly: %.3lf", priemerDiag);

        printf("\nPriemer cisel nad diagonalou: %.3lf", priemerNadDiag); //vypis priemerov matice

        printf("\nPriemer cisel pod diagonalou: %.3lf", priemerPodDiag);

        matica = dealokujMaticu(matica, rozmerRiadky); //volanie funkcie pre dealokaciu matice
        matica = NULL;

        puts("\n\nPre opatovne pouzitie programu zadajte \'1\'"); //moznost opatovneho pouzitia programu bez ukoncenia programu,
        puts("Pre ukoncenie programu zadajte \'2\'");             //mojim zamerom bola simulacia realneho software-oveho produktu

        do
        {
            c = getch();
        }
        while (c != '1' && c != '2');
        if (c == '2')
            break;
        system("cls"); //funkcia pre resetovanie konzoly (otvori prikazovy riadok a napise cls), funkcia funguje len na windows
    }
    return 0;
}

//Funkcia pre bezpecne nacitanie rozmeru
int getInputRozmer()
{
    int input;
    do
    {
        printf("Zadaj rozmer minimalne 1 a maximalne 10000: "); //maximum 10000, aby program nespadol, kvoli nedostatku pamate
        if (scanf("%d", &input) != 1)
        {
            while (getchar() != '\n'); //cistenie bufferu vstupu
            input = 0;
            puts("Neplatny vstup!");
        }
    }
    while (input <= 0 || input > 10000);
    return input;
}
//Funkcia pre bezpecne nacitanie prvku matice
double getInputDouble()
{
    double input;

    while (scanf("%lf", &input) != 1)
    {
        while (getchar() != '\n');
        puts("Neplatny vstup!");
    }
    return input;
}
//Funkcia pre alokaciu dynamickeho 2D pola
double** alokujMaticu(int rozmerRiadky, int rozmerStlpce)
{
    double** matica = malloc(rozmerRiadky * sizeof(double*));  //alokacia riadkov matice
    if (matica == NULL)
    {
        puts("Nepodarilo sa alokovat maticu!");
        return NULL;
    }
    for (int i = 0; i < rozmerRiadky; i++)
    {
        matica[i] = malloc(rozmerStlpce * sizeof(double)); //alokacia stlpcov matice
        if (matica[i] == NULL)
        {
            puts("Nepodarilo sa alokovat maticu!"); //ak nastala chyba, alokovana pamat sa uvolni
            for (int j = 0; j < i; j++)
            {
                free(matica[j]);
            }
            free(matica);
            return NULL;
        }
    }
    return matica;
}

//Funkcia pre dealokaciu dynamickeho 2D pola
double** dealokujMaticu(double** matica, int rozmerRiadky)
{
    if (matica == NULL)
        return NULL;
    for (int i = 0; i < rozmerRiadky; i++) //funkcia postupne uvolni alokovanu maticu
    {
        free(matica[i]);
    }
    free(matica);
    return NULL;
}

//Funkcia pre zadanie matice
void zadajMaticu(double** matica, int rozmerRiadky, int rozmerStlpce)
{
    printf("\nZadaj prvky matice:\n");
    for (int i = 0; i<rozmerRiadky; i++)
    {
        for(int j=0; j<rozmerStlpce; j++)
        {
            printf("Zadaj prvok [%d][%d]: ", i+1, j+1);
            matica[i][j] = getInputDouble(); //volanie funkcie pre bezpecny vstup
        }
        printf("\n");
    }
}
//Funkcia pre generovanie nahodnej matice
void generujMaticu(double** matica, int rozmerRiadky, int rozmerStlpce)
{
    srand(time(NULL)); //funkcia ziska seed aktualneho casu
    for (int i = 0; i<rozmerRiadky; i++)
    {
        for(int j=0; j<rozmerStlpce; j++)//generovanie nahodnych hodnot
        {
            //<0.0;1.0>   cca 32767
            matica[i][j] = ((double)rand() / RAND_MAX) * 200.00 - 100.00; //max hodnota je 100 a min -100
        }
    }
}
//Funkcia pre vypis matice
void vypisMaticu(double** matica, int rozmerRiadky, int rozmerStlpce)
{
    if(rozmerStlpce <= 15 && rozmerRiadky <= 15)
    {
        printf("\nVasa matica:\n\n");
        for (int i = 0; i<rozmerRiadky; i++)
        {
            for(int j=0; j<rozmerStlpce; j++)
            {
                printf("%.2lf \t", matica[i][j]);
            }
            printf("\n\n");
        }
    }
    else
    {
        puts("\nRozmer matice je prilis velky pre vypis!\nMaximalny rozmer pre vypis je 15x15!");
    }
}
//Funkcia pre vypocitanie priemeru na diagonale
double priemerDiagonaly (double** matica, int rozmerRiadky, int rozmerStlpce)
{
    double spocitaneCisla = 0;
    int pocetCisel = 0;
    for(int i=0; i<rozmerRiadky && i < rozmerStlpce; i++) //v podmienke sa beru do uvahy vsetky moznosti rozmerov matic
    {
        spocitaneCisla += matica[i][i]; //pripocitanie k celkovej hodnote, pripocitavaju sa prvky, ktore maju obidva indexy rovnake (1,1 ; 2,2 ; 3,3...)
        pocetCisel++; //zvacsanie poctu pocitanych prvkov
    }
    return spocitaneCisla / pocetCisel; //funkcia riesi dva problemy naraz, kvoli zlepseniu efektivnosti algoritmu. Vracia priemer
}
//Funkcia pre scitanie priemeru cisel pod diagonalou
double priemerPodDiagonalou (double** matica, int rozmerRiadky, int rozmerStlpce)
{
    double spocitaneCisla = 0;
    int pocetCisel = 0;
    for(int i=1; i<rozmerRiadky; i++)
    {
        for(int j=0; j < i && j < rozmerStlpce; j++)
        {
            spocitaneCisla += matica[i][j]; //cyklus prejde len cez tie prvky, ktore su pod diagonalou
            pocetCisel++;
        }
    }
    if (pocetCisel == 0) //kontrola, ak pouzivatel zada maticu 1x1, aby nenastalo delenie nulou
        return 0;
    return spocitaneCisla / pocetCisel; //funkcia riesi dva problemy naraz, kvoli zlepseniu efektivnosti algoritmu. Vracia priemer
}

//Funkcia pre scitanie priemeru cisel nad diagonalou
double priemerNadDiagonalou (double** matica, int rozmerRiadky, int rozmerStlpce)
{
    double spocitaneCisla = 0;
    int pocetCisel = 0;
    for(int i = 0; i < rozmerRiadky && i < rozmerStlpce; i++)
    {
        for(int j = i + 1; j < rozmerStlpce; j++)
        {
            spocitaneCisla += matica[i][j]; //cyklus prejde len cez tie prvky, ktore su nad diagonalou
            pocetCisel++;
        }
    }
    if (pocetCisel == 0) //kontrola, ak pouzivatel zada maticu 1x1, aby nenastalo delenie nulou
        return 0;
    return spocitaneCisla / pocetCisel; //funkcia riesi dva problemy naraz, kvoli zlepseniu efektivnosti algoritmu. Vracia priemer
}

//Funkcia pre zapis matice do binarneho suboru
//najprv mas spravenu maticu, potom sa zapisuje do suboru
int maticaDoBinSuboru(double** matica, int rozmerRiadky, int rozmerStlpce, char* subor)
{
    FILE* f = fopen(subor, "wb"); //otvorenie suboru a kontrola
    if (f == NULL)
    {
        puts("Subor sa nepodarilo otvorit!");
        return 1;
    }
    if (fwrite(&rozmerRiadky, sizeof(rozmerRiadky), 1, f) != 1) //zapise sa rozmer riadkov do suboru z premennej a kontrola
    {
        puts("Nastala chyba pri zapisovani do suboru!");
        fclose(f);
        return 1;
    }
    if (fwrite(&rozmerStlpce, sizeof(rozmerStlpce), 1, f) != 1) //zapise sa rozmer stlpcov do suboru z premennej a kontrola
    {
        puts("Nastala chyba pri zapisovani do suboru!");
        fclose(f);
        return 1;
    }
    for (int i = 0; i < rozmerRiadky; i++)
    {
        if (fwrite(matica[i], sizeof(double), rozmerStlpce, f) != rozmerStlpce) //zapisu sa prvky matice do suboru z premennej,
        {
            //zapise sa cely riadok naraz a kontrola
            puts("Nastala chyba pri zapisovani do suboru!");
            fclose(f);
            return 1;
        }
    }
    if (fclose(f) != 0)
    {
        puts("Subor sa nepodarilo zatvorit!");
        return 1;
    }
    return 0; //ak prebehne funkcia v poriadku, vrati sa hodnota 0, ak nie, tak 1
}

//Funkcia pre citanie matice z binarneho suboru
double** maticaZBinSuboru(int* rozmerRiadky, int* rozmerStlpce, char* subor)//v parametroch funkcie su adresy premmenych pre rozmer z main() pre return
{
    //viac ako jednej hodnoty naraz
    FILE* f = fopen(subor, "rb");
    if (f == NULL)
    {
        puts("Subor sa nepodarilo otvorit!");
        return NULL;
    }
    if (fread(rozmerRiadky, sizeof(*rozmerRiadky), 1, f) != 1) //zapise sa rozmer riadkov zo suboru do premennej a kontrola
    {
        puts("Nastala chyba pri citani zo suboru!");
        fclose(f);
        return NULL;
    }
    if (fread(rozmerStlpce, sizeof(*rozmerStlpce), 1, f) != 1) //zapise sa rozmer stlpcov zo suboru do premennej a kontrola
    {
        puts("Nastala chyba pri citani zo suboru!");
        fclose(f);
        return NULL;
    }

    printf("Rozmer matice: [%d] x [%d]\n", *rozmerRiadky, *rozmerStlpce);

    if(*rozmerRiadky <= 0 || *rozmerStlpce <= 0) { //v pripadne pouzitia suboru z externeho prostredia sa kontroluju rozmery,
        puts("Nespravny vstup rozmeru!");           //no program nedovoli zapisat do suboru rozmery, ktore su nespravne
        return NULL;
    }

    double** matica = alokujMaticu (*rozmerRiadky, *rozmerStlpce); //alokacia matice
    for (int i = 0; i < *rozmerRiadky; i++)
    {
        if (fread(matica[i], sizeof(double), *rozmerStlpce, f) != *rozmerStlpce) //zapisu sa prvky matice zo suboru do premennej,
        {
            ////zapise sa cely riadok naraz a kontrola
            puts("Nastala chyba pri citani zo suboru!");
            fclose(f);
            return NULL;
        }
    }
    if (fclose(f) != 0)
    {
        puts("Subor sa nepodarilo zatvorit!");
        return NULL;
    }
    return matica; //vrati sa pointer na alokovanu maticu
}


//Lukas Hochel
