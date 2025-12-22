#include "Jucator.h"

Jucator::Jucator(std::pair<int, int> pozitie, int puncte, int multiplicator, bool jump)
{
    this->pozitie = pozitie;
    this->puncte = puncte;
    this->multiplicator = multiplicator;
    this->jump = jump;
}

std::istream &operator>>(std::istream &in, Jucator &jucator)
{
    in >> jucator.pozitie.first >> jucator.pozitie.second;
    return in;
}

int Jucator::miscare(std::pair<std::string, std::pair<int, int>> &miscare, Harta &harta) // 1 - nu mai exista multiplicator 3x
{                                                                                        // 2 - nu mai exista multiplicator 2x
    if (miscare.first == "WAIT")                                                         // 0 - nu s-a intamplat nimic semnificativ
        return 0;
    this->pozitie = miscare.second;
    std::string valoare = harta.getValoare(miscare.second);
    harta.setValoare(miscare.second);
    if (valoare == "J")
        this->jump = true;
    if (valoare == "D")
    {
        this->multiplicator = this->multiplicator * 2;
        return 2;
    }
    if (valoare == "T")
    {
        this->multiplicator = this->multiplicator * 3;
        return 1;
    }
    if (isdigit(valoare.at(0)))
        this->puncte += stoi(valoare) * multiplicator;
    return 0;
}

bool Jucator::getJump() const
{
    return jump;
}

std::pair<int, int> Jucator::getPozitie() const
{
    return this->pozitie;
}

int Jucator::getPuncte() const
{
    return this->puncte;
}
