#include "Harta.h"

Harta::Harta()
{
    this->puncteImportante.resize(3);
    for (auto &i : this->puncteImportante)
        i = {-1, -1};
}

// === CITIRE === //
std::istream &operator>>(std::istream &in, Harta &harta)
{
    std::string buffer;
    in >> harta.puncteImportante[0].first >> harta.puncteImportante[0].second;
    in >> buffer;
    harta.patrate.resize(harta.n, std::vector<Patrat>(harta.m));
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

// === SETTERI === //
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

void Harta::setHartaGoala(bool hartaGoala)
{
    this->hartaGoala = hartaGoala;
}

// === GETTERI === //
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

bool Harta::getHartaGoala() const
{
    return this->hartaGoala;
}

// === VERFICARE DACA POZITIA E VALIDA === //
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

// === PARCURGEREA MATRICEI PENTRU A STABILI CEL MAI SCURT DRUM DE LA PUNCTELE IMPORTANTANTE SPRE ALTE PUNCTE === //
void Harta::BFS(std::pair<int, int> punctInitial, int tipPunct, bool jump)
{
    if (punctInitial.first == -1)
        return;
    auto [directiaX, directiaY] = miscariPosibile(jump);

    int distantaPunct = 0;
    std::queue<std::pair<int, int>> coadaPatrate;
    coadaPatrate.push(punctInitial);
    this->patrate[punctInitial.first][punctInitial.second].setDistantaPunct(tipPunct, distantaPunct);

    while (!coadaPatrate.empty())
    {
        std::pair<int, int> punctCurent = coadaPatrate.front();
        coadaPatrate.pop();
        distantaPunct = this->patrate[punctCurent.first][punctCurent.second].getDistantaPunct(tipPunct) + 1;
        for (unsigned int i = 0; i < directiaX.size(); i++)
        {
            int pozitiaUrmatoareX = punctCurent.second + directiaX[i];
            int pozitiaUrmatoareY = punctCurent.first + directiaY[i];
            int distantaPas = directiaX[i] + directiaY[i];
            std::string directia = "";
            if (abs(distantaPas) == 2)
                directia = (directiaX[i]) ? "orizontala" : "verticala";

            if (tipPunct != 0 && std::pair<int, int>{pozitiaUrmatoareY, pozitiaUrmatoareX} == this->puncteImportante[0])
                continue;

            if (pozitieValida(*this, pozitiaUrmatoareX, pozitiaUrmatoareY, directia, distantaPas) && this->patrate[pozitiaUrmatoareY][pozitiaUrmatoareX].getDistantaPunct(tipPunct) == -1)
            {
                coadaPatrate.push({pozitiaUrmatoareY, pozitiaUrmatoareX});
                this->patrate[pozitiaUrmatoareY][pozitiaUrmatoareX].setDistantaPunct(tipPunct, distantaPunct);
            }
        }
    }
}

// === VERIFICARE POZITII IN CARE MA POT MISCA === //
std::pair<std::vector<int>, std::vector<int>> miscariPosibile(bool jump)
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

std::string Harta::verificarePozitiiVecine(std::pair<int, int> &pozitieCurenta, int tipPunct, bool jump)
{
    auto [directiaX, directiaY] = miscariPosibile(jump);
    Patrat patratCurent = this->patrate[pozitieCurenta.first][pozitieCurenta.second];
    std::pair<Patrat, std::pair<int, int>> miscareCeaMaiBuna = {patratCurent, pozitieCurenta};
    bool miscareRealizata = false;
    for (unsigned int i = 0; i < directiaX.size(); i++)
    {
        int pozitiaUrmatoareX = pozitieCurenta.second + directiaX[i];
        int pozitiaUrmatoareY = pozitieCurenta.first + directiaY[i];
        int distantaPas = directiaX[i] + directiaY[i];
        std::string directia = "";
        if (abs(distantaPas) == 2)
            directia = (directiaX[i]) ? "orizontala" : "verticala";

        if (pozitieValida(*this, pozitiaUrmatoareX, pozitiaUrmatoareY, directia, distantaPas))
        {
            if (compararePozitii(miscareCeaMaiBuna.first, this->patrate[pozitiaUrmatoareY][pozitiaUrmatoareX], tipPunct, jump))
            {
                miscareCeaMaiBuna.first = this->patrate[pozitiaUrmatoareY][pozitiaUrmatoareX];
                miscareCeaMaiBuna.second = {pozitiaUrmatoareY, pozitiaUrmatoareX};
                miscareRealizata = true;
            }
        }
    }
    if (!miscareRealizata)
        miscareCeaMaiBuna.second = BFSResurse(pozitieCurenta, jump);
    std::string miscare = "WAIT";
    if (pozitieCurenta != miscareCeaMaiBuna.second && miscareCeaMaiBuna.second != std::pair<int, int>{-1, -1})
    {
        miscare = "MOVE";
        pozitieCurenta = miscareCeaMaiBuna.second;
    }
    return miscare;
}

// x = pozitia.second ; y = pozitia.first
// === Caut resurse in cazul in care nu am acces sau nu exista multiplicator si am suficiente runde === //
std::pair<int, int> Harta::BFSResurse(std::pair<int, int> pozitieInitiala, bool jump)
{
    std::vector<std::vector<std::pair<int, int>>> parinti(this->n, std::vector<std::pair<int, int>>(this->m, {-2, -2}));
    parinti.resize(this->n, std::vector<std::pair<int, int>>(this->m, {-2, -2}));
    std::queue<std::pair<int, int>> coadaPatrate;
    coadaPatrate.push(pozitieInitiala);
    parinti[pozitieInitiala.first][pozitieInitiala.second] = {-1, -1}; // marchez pozitia de start
    std::pair<int, int> patratValoros = {-1, -1};
    auto [directiaX, directiaY] = miscariPosibile(jump);

    while (!coadaPatrate.empty())
    {
        std::pair<int, int> pozitieCurenta = coadaPatrate.front();
        coadaPatrate.pop();

        if (pozitieCurenta != pozitieInitiala)
        {
            std::string valoare = this->patrate[pozitieCurenta.first][pozitieCurenta.second].getValoare();
            bool patratValorosGasit = false;

            if ((valoare == "J" && !jump) || (isdigit(valoare[0]) && stoi(valoare) != 0))
                patratValorosGasit = true;

            if (patratValorosGasit)
            {
                patratValoros = pozitieCurenta;
                break;
            }
        }

        for (unsigned int i = 0; i < directiaX.size(); i++)
        {
            int pozitiaUrmatoareX = pozitieCurenta.second + directiaX[i];
            int pozitiaUrmatoareY = pozitieCurenta.first + directiaY[i];
            int distantaPas = directiaX[i] + directiaY[i];

            std::string directia = "";
            if (abs(distantaPas) == 2)
                directia = (directiaX[i]) ? "orizontala" : "verticala";

            if (pozitieValida(*this, pozitiaUrmatoareX, pozitiaUrmatoareY, directia, distantaPas))
            {
                if (parinti[pozitiaUrmatoareY][pozitiaUrmatoareX].first == -2)
                {
                    parinti[pozitiaUrmatoareY][pozitiaUrmatoareX] = {pozitieCurenta.first, pozitieCurenta.second};
                    coadaPatrate.push({pozitiaUrmatoareY, pozitiaUrmatoareX});
                }
            }
        }
    }

    if (patratValoros.first == -1)
        return {-1, -1};

    std::pair<int, int> pas = patratValoros;
    while (parinti[pas.first][pas.second] != pozitieInitiala)
    {
        pas = parinti[pas.first][pas.second];

        if (pas.first == -1)
            return {-1, -1};
    }
    return pas;
}

// === Initializez distantele catre punctele importante pentru fiecare patrat === //
void Harta::initiaizareDistante()
{
    for (int i = 0; i < this->n; i++)
        for (int j = 0; j < this->m; j++)
            this->patrate[i][j].initializareDistante();
}

// === FUNCTII AJUTATOARE === //
int sign(int &numar)
{
    if (numar == 0)
        return 0;
    return (numar > 0) ? 1 : -1;
}

// === AFISARI(Debugging) === ///
void Harta::afisareBFS()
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