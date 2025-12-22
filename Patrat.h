#pragma once
#include <iostream>
#include <string>
#include <vector>

class Patrat {
    std::string valoare;
    std::vector<int> distanteImportante; // distanteImportante[0] = distanta pana la punctul final; ...[1] = distanta pana la multiplicatorul 3x; 
                                         // ...[2] = distanta pana la multiplicatorul 2x
public:
    Patrat();
    Patrat(std::string& valoare, int distanta = -1);

    void setDistantaFinal(int& distantaFinal);
    void setDistantaMultiplicator3x(int& distantaPunct);
    void setDistantaMultiplicator2x(int& distantaPunct);
    void setValoare(std::string valoareNoua = "0");
    
    void setDistantaPunct(int tipPunct, int& distantaPunct);

    int getDistantaFinal() const;
    int getDistantaPunct(int tipPunct) const;
    std::string getValoare() const;

    friend std::istream& operator>>(std::istream& in, Patrat& patrat);

    void initializareDistante(int distanta = -1);

    friend bool functieVerificare(Patrat& valoareaCeaMaiBuna, Patrat& patrat, int tipPunct, int runde, bool jump);
};

int getScor(std::string valoare, bool jump);