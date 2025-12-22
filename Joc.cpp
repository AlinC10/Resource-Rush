#include "Joc.h"

Joc::Joc()
{
}

void Joc::calculDistante(bool jump)
{
    this->harta.BFS(this->harta.getPuncteImportante(0), 0, jump);
    this->harta.BFS(this->harta.getPuncteImportante(1), 1, jump);
    this->harta.BFS(this->harta.getPuncteImportante(2), 2, jump);
}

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

void Joc::startJoc(std::istream &fisierIntrare, std::ostream &fisierIesire)
{
    std::string buffer;
    fisierIntrare >> buffer;
    bool jumpActivat = false;
    while (1)
    {
        if (!jumpActivat && this->jucator.getJump())
        {
            this->harta.reinitiaizareDistante();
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
        this->adversar.adaugareIstoricMiscari(miscare);
        // if(this->jucator.getPozitie() == this->harta.getPuncteImportante[0])
        miscare = this->strategieMiscare(this->jucator.getPozitie());
        this->harta.setPuncteImportante(this->jucator.miscare(miscare, this->harta));
        fisierIesire
            << miscare.first << " " << miscare.second.first << " " << miscare.second.second << std::endl;
        this->runde--;
    }
    // fisierIesire << this->jucator.getPuncte();
    // this->harta.afisareBSF();
}

std::pair<std::string, std::pair<int, int>> Joc::strategieMiscare(std::pair<int, int> pozitiaCurenta)
{
    // logica miscarilor
    // verifica sa am suficiente runde, altfel fug spre final
    // prima data merg dupa multiplicator 3x, apoi 2x
    // daca am jump aproape, il aleg si rulez BFS din nou
    // altfel aleg punctul cu cea mai mare valoare
    // T > D > J > puncte
    // pana colectez multiplicatorul incerc sa evit cat mai multe puncte pe care le colectez dupa(test, s-ar putea sa nu mearga)

    Patrat patratCurent = this->harta.getPatrat(pozitiaCurenta);
    std::pair<std::vector<int>, std::vector<int>> directii = miscariPosibile(this->harta, this->jucator.getJump());
    std::string miscare = "WAIT";
    std::pair<int, int> pozitiaAnterioara = this->harta.getPozitieAnterioara();
    std::pair<int, int> punctFinal = this->harta.getPuncteImportante(0);

    if (this->runde <= patratCurent.getDistantaPunct(0) + 1)
    {
        miscare = this->harta.verificarePozitiiUrmatoare(directii, pozitiaCurenta, 0, this->runde, this->jucator.getJump());
    }
    else if (this->harta.getPuncteImportante(1).first != -1) // exista punct 3x
    {
        miscare = this->harta.verificarePozitiiUrmatoare(directii, pozitiaCurenta, 1, this->runde, this->jucator.getJump());
    }
    else if (this->harta.getPuncteImportante(2).first != -1) // exista punct 2x
    {
        miscare = this->harta.verificarePozitiiUrmatoare(directii, pozitiaCurenta, 2, this->runde, this->jucator.getJump());
    }
    else // e punct cu puncte / jump
    {
        miscare = this->harta.verificarePozitiiUrmatoare(directii, pozitiaCurenta, -1, this->runde, this->jucator.getJump());
    }
    return {miscare, pozitiaCurenta};
}
