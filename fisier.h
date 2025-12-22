#ifndef FISIER_H
#define FISIER_H

#include <iostream>
#include <fstream>

void afisareEroareFisier(const char* numeFisier);
void deschidereFisier(const char* numeFisier, std::ifstream& fisier);
void deschidereFisier(const char* numeFisier, std::ofstream& fisier);

#endif