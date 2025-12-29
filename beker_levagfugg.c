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

void bekert_adatok(char *kerdes, char *adat, int max_hossz, const char *mi, int tipus) {
    int ertek;
    do {
        printf("%s", kerdes);
        if (fgets(adat, max_hossz, stdin) == NULL) {
            printf("Hiba a beolvasaskor!\n");
            continue;
        }

        //hossz ellenörése és a buffer uritése
         if (!adatok_hosszellenorzese(adat, max_hossz)) {
            printf("Hiba: A %s túl hosszú! Maximum %d karakter lehet.\n", mi, max_hossz - 1);
            while(getchar() != '\n');  // Kiürítjük a pufferet
            continue;
        }
        // Sortörés eltávolítása
        int hossz = strlen(adat);
        if (adat[hossz - 1] == '\n') {
            adat[hossz - 1] = '\0';
            hossz--;
        }

        // Üres vagy csak szóközöket tartalmazó bemenet ellenőrzése
        if (strlen(adat) == 0 || strspn(adat, " ") == strlen(adat)) {
            printf("Hiba: Kötelezö a mezöt kitölteni!\n");
            continue;
        }


        // Típus szerinti ellenőrzés
        if (tipus == 1) {
            ertek = ellenorzo_fugg_szoveg(adat, mi);
        } else if (tipus == 2) {
            ertek = ellenorzo_fugg_szam(adat);
        } else {
            continue;
        }

    } while (strlen(adat) == 0 || strspn(adat, " ") == strlen(adat) || !ertek || !adatok_hosszellenorzese(adat, max_hossz));
}


void tabla_kiir(lista** telefonkonyv) {
    lista* aktualis_elem = *telefonkonyv;


    printf("+----------------------|----------------------|----------------------|----------------------+\n");
    printf("| %-20s  | %-20s  | %-20s  | %-20s  |\n", "Név", "Foglalkozás", "Cím", "Telefonszám");
    printf("+----------------------|----------------------|----------------------|----------------------+\n");


    while (aktualis_elem != NULL) {
        printf("| %-20s | %-20s | %-20s | %-20s |\n",
               aktualis_elem->nev,
               aktualis_elem->foglalkozas,
               aktualis_elem->cim,
               aktualis_elem->telefonszam);
        printf("+----------------------|----------------------|----------------------|----------------------+\n");
        aktualis_elem = aktualis_elem->kovetkezo;
    }

}


