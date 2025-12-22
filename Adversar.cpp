#include "Adversar.h"

Adversar::Adversar() : Jucator()
{

}

void Adversar::adaugareIstoricMiscari(std::pair<std::string, std::pair<int, int>>& miscare) 
{
    ultimeleMiscari.push_back(miscare);
}