#pragma once
#include <iostream>
#include "Harta.h"

class Jucator 
{
protected:
    std::pair<int, int> pozitie;
    int puncte;
    int multiplicator;
    bool jump;

public:
    Jucator(std::pair<int, int> pozitie = {0, 0}, int puncte = 0, int multiplicator=1, bool jump=false);

    bool getJump() const;
    std::pair<int, int> getPozitie() const;
    int getPuncte() const;

    void strategieMiscare(std::pair<std::string, std::pair<int, int>>& miscare, Harta& harta);
    int miscare(std::pair<std::string, std::pair<int, int>>& miscare, Harta& harta);
    friend std::istream& operator>>(std::istream& in, Jucator& jucator);
};