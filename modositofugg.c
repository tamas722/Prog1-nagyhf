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

void rekord_hozzaadas(lista** telefonkonyv) {
    lista* ujRekord = (lista*)malloc(sizeof(lista));
    if (ujRekord == NULL) {
        fprintf(stderr, "Memoriafoglalasi hiba\n");
        return;
    }

    printf("Add meg az uj rekord adatait:\n");
    bekert_adatok("Nev: ", ujRekord->nev, hossz_nev, "nev", 1);
    bekert_adatok("Foglalkozas: ", ujRekord->foglalkozas, hossz_foglalkozas, "foglalkozas", 1);
    bekert_adatok("Cim: ", ujRekord->cim, hossz_cim, "cim", 3);
    bekert_adatok("Telefonszam: ", ujRekord->telefonszam, hossz_telefonszam, "telefonszam", 2);

    ujRekord->kovetkezo = *telefonkonyv;
    *telefonkonyv = ujRekord;
    printf("Rekord sikeresen hozzaadva!\n");
}





void rekord_modositas(lista* telefonkonyv) {
     printf("Adja meg a keresett nevet: ");
    char keresett_nev[hossz_nev];
   scanf(" %50[^\n]", keresett_nev);
    levagas();
    lista* aktualis_elem = telefonkonyv;
    while (aktualis_elem != NULL) {
        if (strcmp(aktualis_elem->nev, keresett_nev) == 0) {
            rekord_kiir(aktualis_elem);
            bekert_adatok("Modositsa a nev uj erteket: ",aktualis_elem->nev,hossz_nev,"nev",1);
            bekert_adatok("Modositsa a foglalkozas uj erteket: ",aktualis_elem->foglalkozas,hossz_foglalkozas,"foglalkozas",1);
            bekert_adatok("Modositsa a cim uj erteket: ",aktualis_elem->cim,hossz_cim,"cim",3);
            bekert_adatok("Modositsa a telefonszam uj erteket: ",aktualis_elem->telefonszam,hossz_telefonszam,"telefonszam",2);

            printf("Rekord sikeresen modositva!\n");
            return;
        }
        aktualis_elem = aktualis_elem->kovetkezo;
    }
    printf("Nincs ilyen nev a telefonkönyvben.\n");
}

void rekord_torles(lista** telefonkonyv) {

    char keresett_nev[hossz_nev];

    printf("Torlendo nev: ");
    scanf(" %50[^\n]", keresett_nev);


    lista* aktualis_elem = *telefonkonyv;
    lista* elozo_elem = NULL;

    while (aktualis_elem != NULL) {
        if (strstr(aktualis_elem->nev, keresett_nev) != NULL) {
            rekord_kiir(aktualis_elem);

            if (elozo_elem == NULL) {
                *telefonkonyv = aktualis_elem->kovetkezo;
            } else {
                elozo_elem->kovetkezo = aktualis_elem->kovetkezo;
            }

            free(aktualis_elem);
            printf("Rekord torolve!\n");
            return;
        }
        elozo_elem = aktualis_elem;
        aktualis_elem = aktualis_elem->kovetkezo;
    }
    printf("Nincs ilyen nev a telefonkonyvben.\n");
}
