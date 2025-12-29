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

void levagas() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


bool wildcard_kereses(const char* atvesz, const char* megvizsgal) {
    while (*atvesz) {
        if (*atvesz == '*') {
            if (*(atvesz + 1) == '\0') {
                return true;
            }
            while (*megvizsgal && *megvizsgal != *(atvesz + 1)) {   //  a következõ karakter elõfordulásának ellönérzése
                ++megvizsgal;
            }
        } else {
            if (*megvizsgal != *atvesz) {   // ha a karakterek nem egyeznek
                return false;
            }
            ++megvizsgal;
        }
        ++atvesz;
    }

    // Ha mindkét string véget ért, akkor a minta illeszkedik
    return !*megvizsgal && !*atvesz;
}


void kereses_nev_szerint(lista* telefonkonyv, const char* keresettNevMinta) {
    lista* aktualis_elem = telefonkonyv;
    int talalat=0;
    while (aktualis_elem != NULL) {
        if (wildcard_kereses(keresettNevMinta, aktualis_elem->nev)) {
            rekord_kiir(aktualis_elem);
            int talalat=1;
        }
        aktualis_elem = aktualis_elem->kovetkezo;
    }
    if (!talalat) {
        printf("A keresett nev nem talalhato a telefonkönyvben.\n");
        return;
    }
}



void kereses_telefonszamhoz(lista* telefonkonyv, const char* keresett_telefonszam) {
    lista* aktualis_elem = telefonkonyv;
    int talalat=0;
    while (aktualis_elem != NULL) {
        if (strcmp(keresett_telefonszam, aktualis_elem->telefonszam) == 0) {
            rekord_kiir(aktualis_elem);
            talalat=1;
        }
        aktualis_elem = aktualis_elem->kovetkezo;
    }
    if (!talalat) {
        printf("A keresett cim nem talalhato a telefonkönyvben.\n");
        return;
    }

}

void kereses_cimhez(lista* telefonkonyv, const char* keresett_cim) {
    lista* aktualis_elem = telefonkonyv;
    int talalat = 0;
    while (aktualis_elem != NULL) {
        if (strcmp(keresett_cim, aktualis_elem->cim) == 0) {
            rekord_kiir(aktualis_elem);
            talalat=1;
        }
        aktualis_elem = aktualis_elem->kovetkezo;
    }
     if (!talalat) {
        printf("A keresett cim nem talalhato a telefonkönyvben.\n");
        return;
    }
}




void kereses_foglalkozashoz(lista* telefonkonyv, const char* keresett_foglalkozas) {
    lista* aktualis_elem = telefonkonyv;
    int talalat = 0;

    while (aktualis_elem != NULL) {
        if (strcmp(keresett_foglalkozas, aktualis_elem->foglalkozas) == 0) {
            rekord_kiir(aktualis_elem);
            talalat = 1;
        }
        aktualis_elem = aktualis_elem->kovetkezo;
    }

    if (!talalat) {
        printf("A keresett foglalkozas nem talalhato a telefonkönyvben.\n");
        return;
    }
}

void kereses(lista* telefonkonyv) {
    int kereset_tipus;
    printf("Keresesi tipus (0 - Nev, 1 - Cim, 2 - Telefonszam, 3 - Foglalkozas): ");
    scanf("%d", &kereset_tipus);
    levagas();

    char keresett_nev_minta[hossz_nev];
    char keresett_foglalkozas_minta[hossz_foglalkozas];
    char keresett_cim_minta[hossz_cim];
    char keresett_telefonszam_minta[hossz_telefonszam];

    switch (kereset_tipus) {
        case NEV:
            printf("Keresett nev (wildcard karakterrel): ");
            scanf(" %50[^\n]", keresett_nev_minta);
            kereses_nev_szerint(telefonkonyv, keresett_nev_minta);
            break;
        case CIM:
            printf("Keresett cim: ");
            scanf(" %50[^\n]", keresett_cim_minta);
            kereses_cimhez(telefonkonyv, keresett_cim_minta);
            break;
        case TELEFONSZAM:
            printf("Keresett telefonszam : ");
            scanf(" %11[^\n]", keresett_telefonszam_minta);
            kereses_telefonszamhoz(telefonkonyv, keresett_telefonszam_minta);
            break;
        case FOGLALKOZAS:
            printf("Keresett foglalkozas: ");
            scanf(" %50[^\n]", keresett_foglalkozas_minta);
            kereses_foglalkozashoz(telefonkonyv, keresett_foglalkozas_minta);
            break;
        default:
            printf("Ervenytelen keresesi tipus!\n");
            return;
    }
}
