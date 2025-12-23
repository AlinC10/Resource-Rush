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
    this->initializareDistante(distanta);
}

// === SETTERI === //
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

// === GETTERI === //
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

int getScor(std::string valoare, bool jump) // functie pentru departajare in cazul in care distantele
{                                           // fata de punct sunt egale
    if (valoare == "T")
        return 1000;
    if (valoare == "D")
        return 750;
    if (valoare == "J")
        return jump ? 0 : 500;
    if (isdigit(valoare[0]))
        return stoi(valoare);
    return -1;
}


// functie care decide in ce casuta vecina sa se duca jucatorul pe traseul spre un punct important
bool compararePozitii(Patrat &valoareaCeaMaiBuna, Patrat &patrat, int tipPunct, bool jump)
{
    if (tipPunct != -1)
    {
        int scorCurent = getScor(valoareaCeaMaiBuna.valoare, jump);
        int scorNou = getScor(patrat.valoare, jump);
        int distantaCurenta = valoareaCeaMaiBuna.distanteImportante[tipPunct];
        int distantaNoua = patrat.distanteImportante[tipPunct];
        if (tipPunct != 0)
        {
            if (valoareaCeaMaiBuna.valoare == "J")
                return false;

            if (scorNou > 100)
                return true;
        }

        if ((distantaCurenta < distantaNoua && distantaCurenta != -1) || distantaNoua == -1)
            return false;

        if (distantaCurenta > distantaNoua && distantaNoua != -1)
            return true;

        if (distantaCurenta == distantaNoua && scorNou > scorCurent)
            return true;
    }
    return false;
}

// === CITIRE DATE === //
std::istream &operator>>(std::istream &in, Patrat &patrat)
{
    in >> patrat.valoare;
    return in;
}

// === Initializare distante catre punctele importante pentru fiecare patrat === //
void Patrat::initializareDistante(int distanta)
{
    for (auto &i : distanteImportante)
        i = distanta;
}