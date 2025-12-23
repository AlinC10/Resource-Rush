#include "Joc.h"

Joc::Joc()
{
}

// === Calcul distante pentru fiecare punct important === //
void Joc::calculDistante(bool jump)
{
    this->harta.BFS(this->harta.getPuncteImportante(0), 0, jump);
    this->harta.BFS(this->harta.getPuncteImportante(1), 1, jump);
    this->harta.BFS(this->harta.getPuncteImportante(2), 2, jump);
}

// === CITIRE DATE === //
std::istream &operator>>(std::istream &in, Joc &dateleJocului)
{
    std::string buffer;
    int n, m;
    in >> buffer >> n >> m >> dateleJocului.runde;
    in >> dateleJocului.jucator;
    in >> dateleJocului.adversar;

    dateleJocului.harta.setN(n);
    dateleJocului.harta.setM(m);
    in >> dateleJocului.harta;
    return in;
}

// === Functie in care citesc miscarile adversarului si aplic logica miscarilor la jucator === //
void Joc::startJoc(std::istream &fisierIntrare, std::ostream &fisierIesire)
{
    std::string buffer;
    fisierIntrare >> buffer;
    bool jumpActivat = false;
    while (1)
    {
        if (!jumpActivat && this->jucator.getJump())
        {
            this->harta.initiaizareDistante();
            this->calculDistante(this->jucator.getJump());
            jumpActivat = true;
        }
        std::pair<std::string, std::pair<int, int>> miscare;
        fisierIntrare >> buffer >> buffer;
        if (fisierIntrare.eof())
            break;

        fisierIntrare >> miscare.first;
        if (miscare.first == "WAIT")
            miscare.second = {-1, -1};
        else
            fisierIntrare >> miscare.second.first >> miscare.second.second;
        this->harta.setPuncteImportante(this->adversar.miscare(miscare, this->harta));
        miscare = this->strategieMiscare(this->jucator.getPozitie());
        this->harta.setPuncteImportante(this->jucator.miscare(miscare, this->harta));

        fisierIesire
            << miscare.first << " " << miscare.second.first << " " << miscare.second.second << std::endl;
        this->runde--;
    }
}

std::pair<std::string, std::pair<int, int>> Joc::strategieMiscare(std::pair<int, int> pozitiaCurenta)
{
    // logica miscarilor
    // verifica sa am suficiente runde, altfel fug spre final
    // prima data merg dupa multiplicator 3x, apoi 2x
    // daca am jump aproape, il aleg si rulez BFS din nou
    // altfel aleg punctul cu cea mai mare valoare
    // T > D > J > puncte

    Patrat patratCurent;
    if (!this->harta.getHartaGoala())
        patratCurent = this->harta.getPatrat(pozitiaCurenta);
    std::string miscare = "WAIT";
    std::pair<int, int> punctFinal = this->harta.getPuncteImportante(0);
    bool jump = this->jucator.getJump();
    int tipPunct = -1; // cazul default(cauta jump (daca nu are) sau cea mai buna resursa aproape)

    if (this->runde <= patratCurent.getDistantaPunct(0) + 1 || this->harta.getHartaGoala()) // nu mai sunt suficiente runde sau harta e goala
        tipPunct = 0;                                                                       // deci trebuie sa ma duc spre final

    else if (this->harta.getPuncteImportante(1).first != -1) // exista punct 3x
        tipPunct = 1;
    else if (this->harta.getPuncteImportante(2).first != -1) // exista punct 2x
        tipPunct = 2;

    miscare = this->harta.verificarePozitiiVecine(pozitiaCurenta, tipPunct, jump);

    if (miscare == "WAIT" && pozitiaCurenta != punctFinal)
    {
        this->harta.setHartaGoala(true);
        this->strategieMiscare(pozitiaCurenta); // ma duc spre final
    }

    return {miscare, pozitiaCurenta};
}

// === Afisare pentru debugging === //
std::ostream &operator<<(std::ostream &out, Joc &dateleJocului)
{
    std::pair punctFinal = dateleJocului.harta.getPunctFinal();
    out << "n = " << dateleJocului.harta.getN() << "\tm = " << dateleJocului.harta.getM() << "\trunde = " << dateleJocului.runde << std::endl;
    out << "Punct final: " << punctFinal.first << punctFinal.second << std::endl
        << std::endl;
    out << "Harta" << std::endl;
    out << dateleJocului.harta;
    return out;
}