#pragma once
#include "Patrat.h"
#include <vector>
#include <queue>
#include <functional>

class Harta
{
    int n;
    int m;
    std::vector<std::pair<int, int>> puncteImportante;
    std::vector<std::vector<Patrat>> patrate;
    bool hartaGoala;

public:
    Harta();

    void setN(int &n);
    void setM(int &m);
    void setValoare(std::pair<int, int> &punct, std::string valoareNoua = "0");
    void setPuncteImportante(int tipPunct);
    void setHartaGoala(bool hartaGoala);

    int getN() const;
    int getM() const;
    Patrat getPatrat(std::pair<int, int> pozitie) const;
    std::pair<int, int> getPunctFinal() const;
    std::pair<int, int> getPuncteImportante(int tipPunct) const;
    std::string getValoare(std::pair<int, int> &punct) const;
    bool getHartaGoala() const;

    friend std::istream &operator>>(std::istream &in, Harta &harta);
    friend std::ostream &operator<<(std::ostream &out, Harta &harta);
    friend bool pozitieValida(Harta &harta, int &pozitieX, int &pozitieY, std::string directia, int distantaParcursa);

    void BFS(std::pair<int, int> punctInitial, int tipPunct, bool jump = false);
    std::string verificarePozitiiVecine(std::pair<int, int> &pozitieCurenta, int tipPunct, bool jump);
    void initiaizareDistante();

    void afisareBFS();

    std::pair<int, int> BFSResurse(std::pair<int, int> pozitieCurenta, bool jump);
};

std::pair<std::vector<int>, std::vector<int>> miscariPosibile(bool jump);
int sign(int &numar);