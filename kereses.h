#ifndef KERESES_H_INCLUDED
#define KERESES_H_INCLUDED

void levagas();
bool wildcard_kereses(const char* atvesz, const char* megvizsgal);
void kereses_nev_szerint(lista* telefonkonyv, const char* keresettNevMinta);
void kereses_telefonszamhoz(lista* telefonkonyv, const char* keresett_telefonszam);
void kereses_cimhez(lista* telefonkonyv, const char* keresett_cim);
void kereses_foglalkozashoz(lista* telefonkonyv, const char* keresett_foglalkozas);
void kereses(lista* telefonkonyv);

#endif // KERESES_H_INCLUDED
