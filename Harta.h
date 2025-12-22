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
    std::pair<int, int> pozitieAnterioara;

public:
    Harta();

    void setN(int &n);
    void setM(int &m);
    void setValoare(std::pair<int, int> &punct, std::string valoareNoua = "0");
    void setPuncteImportante(int tipPunct);

    int getN() const;
    int getM() const;
    Patrat getPatrat(std::pair<int, int> pozitie) const;
    std::pair<int, int> getPunctFinal() const;
    std::pair<int, int> getPuncteImportante(int tipPunct) const;
    std::string getValoare(std::pair<int, int> &punct) const;

    friend std::istream &operator>>(std::istream &in, Harta &harta);
    friend std::ostream &operator<<(std::ostream &out, Harta &harta);
    friend bool pozitieValida(Harta &harta, int &pozitieX, int &pozitieY, std::string directia, int distantaParcursa);
    friend std::pair<std::vector<int>, std::vector<int>> miscariPosibile(Harta &harta, bool jump);

    void BFS(std::pair<int, int> punctInitial, int tipPunct, bool jump = false);
    std::string verificarePozitiiUrmatoare(std::pair<std::vector<int>, std::vector<int>> &directii, std::pair<int, int> &pozitieCurenta, int tipPunct, int runde, bool jump);
    void reinitiaizareDistante();

    void afisareBSF();

    void setPozitieAnterioara(std::pair<int, int> pozitie);
    std::pair<int, int> getPozitieAnterioara() const;
};