#include "Jucator.h"

Jucator::Jucator(std::pair<int, int> pozitie, int puncte, int multiplicator, bool jump)
{
    this->pozitie = pozitie;
    this->puncte = puncte;
    this->multiplicator = multiplicator;
    this->jump = jump;
}

// === CITIRE DATE === //
std::istream &operator>>(std::istream &in, Jucator &jucator)
{
    jucator.puncte = 0;
    jucator.multiplicator = 1;
    in >> jucator.pozitie.first >> jucator.pozitie.second;
    return in;
}

// === Functie care colecteaza resursa si muta jucatorul/adversarul pe pozita noua === //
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

// === GETTERI === //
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

int Jucator::getMultiplicator() const
{
    return this->multiplicator;
}