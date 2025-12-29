#ifndef KIIRAT_STUCTTIPUS_H_INCLUDED
#define KIIRAT_STUCTTIPUS_H_INCLUDED

#define hossz_nev 50+1
#define hossz_foglalkozas 50+1
#define hossz_cim 50+1
#define hossz_telefonszam 11+1
#define hossz_bekero 50+1

typedef enum {
    NEV,
    CIM,
    TELEFONSZAM,
    FOGLALKOZAS
} kereset_tipus;

typedef struct lista {
    struct lista* kovetkezo;
    char nev[hossz_nev];
    char foglalkozas[hossz_foglalkozas];
    char cim[hossz_cim];
    char telefonszam[hossz_telefonszam];
} lista;

typedef struct {
    uint16_t unicode;
    const char *utf8;
} SymbolMapping;


void rekord_kiir(lista* rekord);
void set_utf8_encoding();
void print_symbol(uint16_t unicode);
void fomenu();
void felszabadit(lista* telefonkonyv);

#endif // KIIRAT_STUCTTIPUS_H_INCLUDED
