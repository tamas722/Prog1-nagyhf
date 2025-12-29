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

void rekordok_mentes_fajlba(lista* telefonkonyv) {
    FILE* fajl = fopen("telefonkonyv.txt", "w");
    if (fajl == NULL) {
        fprintf(stderr, "Fajl megnyitasi hiba\n");
        exit(1);
    }

    lista* aktualis_elem = telefonkonyv;
    while (aktualis_elem != NULL) {
        fprintf(fajl, "%s,%s,%s,%s\n", aktualis_elem->nev, aktualis_elem->foglalkozas, aktualis_elem->cim,aktualis_elem->telefonszam);
        aktualis_elem = aktualis_elem->kovetkezo;
    }

    fclose(fajl);
    printf("Adatok sikeresen mentve a telefonkonyv.txt fajlba.\n");
}

void exportalas_vCard(lista* telefonkonyv) {
    FILE* fajl = fopen("telefonkonyv.vcf", "w");
    if (fajl == NULL) {
        fprintf(stderr, "Fajl megnyitasi hiba\n");
        exit(1);
    }

    lista* aktualis_elem = telefonkonyv;
    while (aktualis_elem != NULL) {
        fprintf(fajl, "BEGIN:VCARD\n");
        fprintf(fajl, "VERSION:3.0\n");
        fprintf(fajl, "FN:%s\n", aktualis_elem->nev);
        fprintf(fajl, "ORG:%s\n", aktualis_elem->foglalkozas);
        fprintf(fajl, "ADR:%s\n", aktualis_elem->cim);
        fprintf(fajl, "TEL:%s\n", aktualis_elem->telefonszam);
        fprintf(fajl, "END:VCARD\n\n");


        aktualis_elem = aktualis_elem->kovetkezo;
    }

    fclose(fajl);
    printf("Adatok sikeresen exportalva a telefonkonyv.vcf fajlba.\n");
}

void beolvasas_vCard(lista** telefonkonyv) {
    char fajlnev[50];
    printf("Add meg a vCard fajl nevet: ");
    fgets(fajlnev, sizeof(fajlnev), stdin);
    int hossz = strlen(fajlnev);
    if (hossz > 0 && fajlnev[hossz - 1] == '\n') {
        fajlnev[hossz - 1] = '\0';  // A sortörés törlése a beolvasott névnél
    }

    FILE* fajl = fopen(fajlnev, "r");
    if (fajl == NULL) {
        fprintf(stderr, "Hiba: A megadott fajl (%s) nem talalhato.\n", fajlnev);
        return;
    }

    char sor[100];  // Sor hossza

    while (fgets(sor, sizeof(sor), fajl) != NULL) {
        if (strstr(sor, "BEGIN:VCARD") != NULL) { // vCard kezdete

            lista* ujRekord = (lista*)malloc(sizeof(lista));
            if (ujRekord == NULL) {
                fprintf(stderr, "Memoriafoglalasi hiba\n");
                exit(1);
            }

            strcpy(ujRekord->nev, "");
            strcpy(ujRekord->foglalkozas, "");
            strcpy(ujRekord->cim, "");
            strcpy(ujRekord->telefonszam, "");

            while (fgets(sor, sizeof(sor), fajl) != NULL) {
                if (strstr(sor, "END:VCARD") != NULL) { // vCard vége
                    break;
                } else if (strstr(sor, "FN:") != NULL) {
                    sscanf(sor, "FN:%99[^\n]", ujRekord->nev);
                } else if (strstr(sor, "ORG:") != NULL) {
                    sscanf(sor, "ORG:%99[^\n]", ujRekord->foglalkozas);
                } else if (strstr(sor, "ADR:") != NULL) {
                    sscanf(sor, "ADR:%99[^\n]", ujRekord->cim);
                } else if (strstr(sor, "TEL:") != NULL) {
                    sscanf(sor, "TEL:%19[^\n]", ujRekord->telefonszam);
                }
            }


            ujRekord->kovetkezo = *telefonkonyv;
            *telefonkonyv = ujRekord;
        }
    }

    fclose(fajl);
    printf("Adatok sikeresen beolvasva a %s fajlbol.\n", fajlnev);
}

