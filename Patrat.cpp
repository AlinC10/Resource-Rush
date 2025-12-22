#include "Patrat.h"

Patrat::Patrat()
{
    this->valoare = "-1";
    this->distanteImportante.resize(3);
    this->initializareDistante();
}

Patrat::Patrat(std::string &valoare, int distanta)
{
    this->valoare = valoare;
    this->initializareDistante();
}

void Patrat::setDistantaFinal(int &distantaFinal)
{
    this->distanteImportante[0] = distantaFinal;
}

void Patrat::setDistantaMultiplicator3x(int &distantaPunct)
{
    this->distanteImportante[1] = distantaPunct;
}

void Patrat::setDistantaMultiplicator2x(int &distantaPunct)
{
    this->distanteImportante[2] = distantaPunct;
}

void Patrat::setDistantaPunct(int tipPunct, int &distantaPunct)
{
    this->distanteImportante[tipPunct] = distantaPunct;
}

void Patrat::setValoare(std::string valoareNoua)
{
    this->valoare = valoareNoua;
}

int Patrat::getDistantaFinal() const
{
    return distanteImportante[0];
}

int Patrat::getDistantaPunct(int tipPunct) const
{
    return distanteImportante[tipPunct];
}

std::string Patrat::getValoare() const
{
    return valoare;
}

std::istream &operator>>(std::istream &in, Patrat &patrat)
{
    in >> patrat.valoare;
    return in;
}

void Patrat::initializareDistante(int distante)
{
    for (auto &i : distanteImportante)
        i = -1;
}

int getScor(std::string valoare, bool jump)
{
    if (valoare == "T")
        return 1000;
    if (valoare == "D")
        return 500;
    if (valoare == "J")
        return jump ? 0 : 100;
    if (isdigit(valoare[0]))
        return stoi(valoare);
    return -1;
}

bool functieVerificare(Patrat &valoareaCeaMaiBuna, Patrat &patrat, int tipPunct, int runde, bool jump)
{
    if (tipPunct == -1 && patrat.getDistantaPunct(0) == 0)
    {
        return false;
    }
    int scorCurent = getScor(valoareaCeaMaiBuna.valoare, jump);
    int scorNou = getScor(patrat.valoare, jump);
    if (tipPunct != -1)
    {
        int distantaCurenta = valoareaCeaMaiBuna.distanteImportante[tipPunct];
        int distantaNoua = patrat.distanteImportante[tipPunct];

        if(tipPunct != 0)
        {
            if (valoareaCeaMaiBuna.valoare == "J")
                return false;
    
            if (patrat.valoare == "J")
                return true;

        }

        if (distantaCurenta < distantaNoua && distantaCurenta != -1 || distantaNoua == -1)
            return false;

        if (distantaCurenta > distantaNoua && distantaNoua != -1)
        {
            if (tipPunct == 0 && runde - 1 < patrat.distanteImportante[tipPunct])
                return false;
            return true;
        }
        if (distantaCurenta == distantaNoua && scorNou > scorCurent)
            return true;
    }
    else
    {
        int distantaCurenta = valoareaCeaMaiBuna.distanteImportante[0];
        int distantaNoua = patrat.distanteImportante[0];
        if (scorNou > scorCurent)
            return true;
        if (scorNou == scorCurent)
        {
            if(distantaNoua < 4) // pentru a face robotul sa exploreze mai mult, sa nu se invarta in jurul punctului final
                distantaNoua = 4;
            if (distantaCurenta > distantaNoua && distantaCurenta != -1 && distantaNoua != 0)
                return true;
        }
    }
    return false;
}