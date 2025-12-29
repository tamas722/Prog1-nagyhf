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


void rekord_kiir(lista* rekord) {
    printf("Nev: %s\n", rekord->nev);
    printf("Foglalkozas: %s\n", rekord->foglalkozas);
    printf("Cim: %s\n", rekord->cim);
    printf("Telefonszám: %s\n\n", rekord->telefonszam);
}


void set_utf8_encoding() {
#ifdef _WIN32
    // UTF-8 kódolás beállítása a Windows konzolra
    SetConsoleOutputCP(CP_UTF8);
    // Konfiguráljuk a konzol betűtípusát Consolas-ra
    system("chcp 65001");  // UTF-8 kódolás
#else
    setlocale(LC_ALL, "");  // Linux/Unix rendszeren beállítja az alapértelmezett kódolást
#endif
}

// Szimbólumok Unicode kódjai és azok UTF-8 reprezentációi
SymbolMapping symbol_mappings[] = {
    {0x270E, "\xE2\x9C\x8E"},  // ✎ (ceruza,sárga)
    {0x270D, "\xE2\x9C\x8D"},  // ✍ (kéz,sárga)
    {0x274C, "\xE2\x9D\x8C"},  // ❌ (x) - Pirosra
    {0x1F50E, "\xF0\x9F\x94\x8E"},  // 🔎 (nagyító,kék)
    {0x1F4E4, "\xF0\x9F\x93\xA4"},  // 📤 (exportálás)
    {0x1F6AA, "\xF0\x9F\x9A\xAA"},   // 🚪 (kilépés)
    {0x1F5C3, "\xF0\x9F\x93\x81"},  // 🗂️ (Mappa, exportálás)
    {0x1F4E5, "\xF0\x9F\x93\xA5"},  // 📥 (Importálás)
    {0x1F4DC, "\xF0\x9F\x93\x9C"},  // 📜 (Tekercs)
};


void print_symbol(uint16_t unicode) {
    // Keresd meg a szimbólumot a tömbben
    for (int i = 0; i < sizeof(symbol_mappings) / sizeof(symbol_mappings[0]); ++i) {
        if (symbol_mappings[i].unicode == unicode) {
            printf("%s", symbol_mappings[i].utf8);
            return;
        }
    }
    // Ha nem találunk megfelelőt, nyomtatunk egy helyettesítő karaktert
    printf("[Nincs találat]");
}

void fomenu() {
   set_utf8_encoding();  // Beállítja az UTF-8 kódolást


    // Menü kiírása szimbólumokkal
    printf("╔═════════════════════════════════════════╗\n");
    printf("║          Telefonkönyv Menü              ║\n");
    printf("╠═════════════════════════════════════════╣\n");
    printf("║ "); print_symbol(symbol_mappings[0].unicode); printf("   1 - Uj rekord letrehozasa           ║\n");  // ✎
    printf("║ "); print_symbol(symbol_mappings[1].unicode); printf("   2 - Rekord modositasa               ║\n");  // ✍
    printf("║ "); print_symbol(symbol_mappings[2].unicode); printf("  3 - Rekord törlese                  ║\n");  // ❌
    printf("║ "); print_symbol(symbol_mappings[3].unicode); printf("  4 - Kereses                         ║\n");  // 🔎
    printf("║ "); print_symbol(symbol_mappings[6].unicode); printf("  5 - Adatok mentese fajlba           ║\n");  // 🗂️
    printf("║ "); print_symbol(symbol_mappings[4].unicode); printf("  6 - Exportalas vCard formatumba     ║\n");  // 📤
    printf("║ "); print_symbol(symbol_mappings[7].unicode); printf("  7 - Importalas vCard fajlbol        ║\n");  // 📥
    printf("║ "); print_symbol(symbol_mappings[8].unicode); printf("  8 - Tartalomjegyzek                 ║\n"); // 📜
    printf("║ "); print_symbol(symbol_mappings[5].unicode); printf("  0 - Kilepes                         ║\n");  // 🚪
    printf("╚═════════════════════════════════════════╝\n");
    printf("\nValassz egy menüpontot [0-8]: ");
}

void felszabadit(lista* telefonkonyv) {
    while (telefonkonyv != NULL) {
        lista* temp = telefonkonyv;
        telefonkonyv = telefonkonyv->kovetkezo;
        free(temp);
    }
}
