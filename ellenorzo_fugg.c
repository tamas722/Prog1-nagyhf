#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <locale.h>
#include <stdint.h>
#include <windows.h>
#include <ctype.h>
#include <string.h>
#include "debugmalloc.h"
#include "kiirat_stucttipus.h"
#include "beker_levagfugg.h"
#include "modositofugg.h"
#include "kereses.h"
#include "fajlba_vcard.h"
#include "ellenorzo_fugg.h"



int csak_betuk(const char* szoveg) {
    for (int i = 0; szoveg[i] != '\0'; i++) {
        if (!isalpha(szoveg[i]) && szoveg[i] != ' ') {
            return 0; // Ha nem betû vagy szóköz, akkor hibás
        }
    }
    return 1;
}


int csak_szamok(const char* szoveg) {
    for (int i = 0; szoveg[i] != '\0'; i++) {
        if (!isdigit(szoveg[i])) {
            return 0;  // Ha nem szám, akkor hibás
        }
    }
    return 1;
}

int adatok_hosszellenorzese(char *adat, int max_hossz) {
    if (strlen(adat) >= max_hossz-1) {
        return 0;
    }
    return 1;
}

int ellenorzo_fugg_szoveg(const char *szoveg,char const *mi)
{

    int valid_karakter;


    valid_karakter = csak_betuk(szoveg);
    if (!valid_karakter) {
        printf("Hiba: A %s csak betüket tartalmazhat!\n",mi);
        return 0;
    }

    return 1;
}

int ellenorzo_fugg_szam(const char *szoveg)
{
    int valid_karakter;


    valid_karakter = csak_szamok(szoveg);
    if (!valid_karakter) {
        printf("Hiba: A telefonszam csak szamjegyeket tartalmazhat!\n");
        return 0;
    }

    return 1;
}
