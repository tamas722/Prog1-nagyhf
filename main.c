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

int main() {
    setlocale(LC_ALL, "hu_HU.UTF-8");

    lista* telefonkonyv = NULL;
    int valasztas;

    do {
         fomenu();
        scanf("%d", &valasztas);
        levagas();
        switch (valasztas) {
            case 1:
                rekord_hozzaadas(&telefonkonyv);
                break;
            case 2:
                rekord_modositas(telefonkonyv);
                break;
            case 3:
                rekord_torles(&telefonkonyv);
                break;
            case 4:
                kereses(telefonkonyv);
                break;
            case 5:
                rekordok_mentes_fajlba(telefonkonyv);
                break;
            case 6:
                exportalas_vCard(telefonkonyv);
                break;
            case 7:
                beolvasas_vCard(&telefonkonyv);
                break;
            case 8:
                tabla_kiir(&telefonkonyv);
                break;
            case 0:
                printf("Kilepes\n");
                break;
            default:
                printf("Ervenytelen valasztas!\n");
        }
    } while (valasztas != 0);

    felszabadit(telefonkonyv);


    return 0;
}
