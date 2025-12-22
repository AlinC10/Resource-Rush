#include "fisier.h"

void afisareEroareFisier(const char* numeFisier) // eroare in cazul in care fisierul nu se deschide
{
    std::cerr << "Fisierul" << numeFisier << "nu a fost deschis";
    exit(1);
}

void deschidereFisier(const char* numeFisier, std::ifstream& fisier)
{
    fisier.open(numeFisier);
    if (!fisier)
        afisareEroareFisier(numeFisier);
}

void deschidereFisier(const char* numeFisier, std::ofstream& fisier)
{
    fisier.open(numeFisier);
    if (!fisier)
        afisareEroareFisier(numeFisier);
}