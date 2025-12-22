#pragma once
#include "Harta.h"
#include "Jucator.h"
#include "Adversar.h"
#include <vector>

class Joc
{
    int runde;
    Harta harta;
    Jucator jucator;
    Adversar adversar;

public:
    Joc();

    void calculDistante(bool jump);

    void startJoc(std::istream &fisierIntrare, std::ostream &fisierIesire);
    std::pair<std::string, std::pair<int, int>> strategieMiscare(std::pair<int, int> pozitiaCurenta);

    friend std::istream &operator>>(std::istream &in, Joc &dateleJocului);
    friend std::ostream &operator<<(std::ostream &out, Joc &dateleJocului);
};