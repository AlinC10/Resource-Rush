#pragma once
#include "Jucator.h"
#include <vector>
#include <string>

class Adversar : public Jucator
{
    std::vector<std::pair<std::string, std::pair<int, int>>> ultimeleMiscari;

public:
    Adversar();

    void adaugareIstoricMiscari(std::pair<std::string, std::pair<int, int>>& miscare);
};