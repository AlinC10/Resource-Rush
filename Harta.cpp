#include "Harta.h"

Harta::Harta()
{
    this->puncteImportante.resize(3);
    for (auto &i : this->puncteImportante)
        i = {-1, -1};
}

std::istream &operator>>(std::istream &in, Harta &harta)
{
    std::string buffer;
    in >> harta.puncteImportante[0].first >> harta.puncteImportante[0].second;
    in >> buffer;
    harta.patrate.resize(harta.n);
    for (int i = 0; i < harta.n; i++)
        harta.patrate[i].resize(harta.m);
    for (int i = 0; i < harta.n; i++)
        for (int j = 0; j < harta.m; j++)
        {
            in >> harta.patrate[i][j];
            if (harta.patrate[i][j].getValoare() == "T")
                harta.puncteImportante[1] = {i, j};
            if (harta.patrate[i][j].getValoare() == "D")
                harta.puncteImportante[2] = {i, j};
        }

    in >> buffer;
    return in;
}

std::ostream &operator<<(std::ostream &out, Harta &harta)
{
    for (int i = 0; i < harta.n; i++)
    {
        for (int j = 0; j < harta.m; j++)
            out << harta.patrate[i][j].getValoare() << " ";
        out << std::endl;
    }
    return out;
}

void Harta::setN(int &n)
{
    this->n = n;
}

void Harta::setM(int &m)
{
    this->m = m;
}

void Harta::setValoare(std::pair<int, int> &punct, std::string valoareNoua)
{
    this->patrate[punct.first][punct.second].setValoare(valoareNoua);
}

void Harta::setPuncteImportante(int tipPunct)
{
    if (tipPunct)
        this->puncteImportante[tipPunct] = {-1, -1};
}

int Harta::getN() const
{
    return n;
}

int Harta::getM() const
{
    return m;
}

Patrat Harta::getPatrat(std::pair<int, int> pozitie) const
{
    return this->patrate[pozitie.first][pozitie.second];
}

std::string Harta::getValoare(std::pair<int, int> &punct) const
{
    return this->patrate[punct.first][punct.second].getValoare();
}

std::pair<int, int> Harta::getPunctFinal() const
{
    return puncteImportante[0];
}

std::pair<int, int> Harta::getPuncteImportante(int tipPunct) const
{
    return puncteImportante[tipPunct];
}

int sign(int &numar)
{
    if (numar == 0)
        return 0;
    return (numar > 0) ? 1 : -1;
}

bool pozitieValida(Harta &harta, int &pozitieX, int &pozitieY, std::string directia, int distantaParcursa)
{
    if (pozitieX < 0 || pozitieX >= harta.m || pozitieY < 0 || pozitieY >= harta.n)
        return false;

    std::string valoare = harta.patrate[pozitieY][pozitieX].getValoare();
    std::vector<std::string> valoriInterzise = {"W", "E", "F"};
    for (auto i : valoriInterzise)
        if (valoare == i)
            return false;
    if (abs(distantaParcursa) == 2)
    {
        if (directia == "orizontala" && harta.patrate[pozitieY][pozitieX + sign(distantaParcursa) * (-1)].getValoare() == "F")
            return false;
        if (directia == "verticala" && harta.patrate[pozitieY + sign(distantaParcursa) * (-1)][pozitieX].getValoare() == "F")
            return false;
    }

    return true;
}

// bool Harta::pozitieVizitata(std::pair<int, int>& directii, int& tipPunct)
// {
//     return (this->patrate[directii.second][directii.first].getDistantaPunct(tipPunct) == -1) ? true : false;
// }

void Harta::BFS(std::pair<int, int> punctInitial, int tipPunct, bool jump)
{
    if (punctInitial.first == -1)
        return;
    auto [directiaX, directiaY] = miscariPosibile(*this, jump); // cu ai

    int distantaPunct = 0;
    std::queue<std::pair<int, int>> coadaPatrate;
    coadaPatrate.push(punctInitial);
    this->patrate[punctInitial.first][punctInitial.second].setDistantaPunct(tipPunct, distantaPunct);

    while (coadaPatrate.size())
    {
        std::pair<int, int> punctCurent = coadaPatrate.front();
        coadaPatrate.pop();
        distantaPunct = this->patrate[punctCurent.first][punctCurent.second].getDistantaPunct(tipPunct) + 1;
        for (int i = 0; i < directiaX.size(); i++)
        {
            int pozitiaUrmatoareX = punctCurent.second + directiaX[i];
            int pozitiaUrmatoareY = punctCurent.first + directiaY[i];
            int distantaPas = directiaX[i] + directiaY[i];
            std::string directia = "";
            if (abs(distantaPas) == 2)
                directia = (directiaX[i]) ? "orizontala" : "verticala";

            if(tipPunct != 0 && std::pair<int, int> {pozitiaUrmatoareY, pozitiaUrmatoareX} == this->puncteImportante[0])
                continue;

            if (pozitieValida(*this, pozitiaUrmatoareX, pozitiaUrmatoareY, directia, distantaPas) && this->patrate[pozitiaUrmatoareY][pozitiaUrmatoareX].getDistantaPunct(tipPunct) == -1)
            {
                coadaPatrate.push({pozitiaUrmatoareY, pozitiaUrmatoareX});
                this->patrate[pozitiaUrmatoareY][pozitiaUrmatoareX].setDistantaPunct(tipPunct, distantaPunct);
            }
        }
    }
    // for(int i = 0; i < this->n; i++)
    // {
    //     for(int j = 0; j < this->m; j++)
    //         std::cout<<this->patrate[i][j].getDistantaPunct(tipPunct)<<" ";
    //     std::cout<<std::endl;
    // }
}

std::pair<std::vector<int>, std::vector<int>> miscariPosibile(Harta &harta, bool jump)
{
    std::vector<int> directiaX = {-1, 0, 0, 1};
    std::vector<int> directiaY = {0, 1, -1, 0};

    if (jump)
    {
        std::vector<int> directiaXJump = {-2, 0, 0, 2};
        directiaX.insert(directiaX.begin(), directiaXJump.begin(), directiaXJump.end());

        std::vector<int> directiaYJump = {0, 2, -2, 0};
        directiaY.insert(directiaY.begin(), directiaYJump.begin(), directiaYJump.end());
    }
    return {directiaX, directiaY};
}

std::string Harta::verificarePozitiiUrmatoare(std::pair<std::vector<int>, std::vector<int>> &directii, std::pair<int, int> &pozitieCurenta, int tipPunct, int runde, bool jump)
{
    auto [directiaX, directiaY] = directii;
    Patrat patratCurent = this->patrate[pozitieCurenta.first][pozitieCurenta.second];
    std::pair<Patrat, std::pair<int, int>> miscareCeaMaiBuna = {patratCurent, pozitieCurenta};
    bool miscareRealizata = false;
    for (int i = 0; i < directiaX.size(); i++)
    {
        int pozitiaUrmatoareX = pozitieCurenta.second + directiaX[i];
        int pozitiaUrmatoareY = pozitieCurenta.first + directiaY[i];
        int distantaPas = directiaX[i] + directiaY[i];
        std::string directia = "";
        if (abs(distantaPas) == 2)
            directia = (directiaX[i]) ? "orizontala" : "verticala";

        if (pozitieValida(*this, pozitiaUrmatoareX, pozitiaUrmatoareY, directia, distantaPas))
        {
            if (functieVerificare(miscareCeaMaiBuna.first, this->patrate[pozitiaUrmatoareY][pozitiaUrmatoareX], tipPunct, runde, jump))
            {    
                miscareCeaMaiBuna.first = this->patrate[pozitiaUrmatoareY][pozitiaUrmatoareX];
                miscareCeaMaiBuna.second = {pozitiaUrmatoareY, pozitiaUrmatoareX};
                miscareRealizata = true;
            }
            else if(!miscareRealizata)
            {    
            if(pozitieAnterioara != std::pair<int, int> {pozitiaUrmatoareY, pozitiaUrmatoareX})
                {
                miscareCeaMaiBuna.first = this->patrate[pozitiaUrmatoareY][pozitiaUrmatoareX];
                miscareCeaMaiBuna.second = {pozitiaUrmatoareY, pozitiaUrmatoareX};
                }
            } 
        }
    }
    std::string miscare = "WAIT";
    if (pozitieCurenta != miscareCeaMaiBuna.second)
    {
        miscare = "MOVE";
        this->pozitieAnterioara = pozitieCurenta;
    }
    pozitieCurenta = miscareCeaMaiBuna.second;
    return miscare;
}

void Harta::reinitiaizareDistante()
{
    for (int i = 0; i < this->n; i++)
        for (int j = 0; j < this->m; j++)
            this->patrate[i][j].initializareDistante();
}

void Harta::afisareBSF()
{
    for (int k = 0; k < 3; k++)
    {
        for (int i = 0; i < this->n; i++)
        {
            for (int j = 0; j < this->m; j++)
                std::cout << this->patrate[i][j].getDistantaPunct(k) << " ";
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }
}

// daca ma aflu intr-o pozitie in care nu am drum spre punctul final, caut jump

std::pair<int, int> Harta::getPozitieAnterioara() const
{
    return this->pozitieAnterioara;
}