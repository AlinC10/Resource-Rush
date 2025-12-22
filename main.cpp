#include "Joc.h"
#include "fisier.h"

// TODO: cand ajunge inconjurat de 0 nu stie unde sa se duca si asteapta si sa degeaba pana mai raman putin runde cand fuge spre final
// TODO: daca are doar jump langa el nu stie ce sa faca si nu raspunde
int main(int argc, char* argv[])
{
    // if(argc != 3)
    // {
    //     std::cout<<"Programul nu a primit destule argumente";
    //     exit(1);
    // }
    // std::ifstream fisierIntrare;
    // deschidereFisier(argv[1] ,fisierIntrare);
    // Joc joc;
    // fisierIntrare>>joc;
    // joc.calculDistante(false);
    
    // std::ofstream fisierIesire;
    // deschidereFisier(argv[2], fisierIesire);

    // joc.startJoc(fisierIntrare, fisierIesire);
    
    // fisierIntrare.close();
    // fisierIesire.close();
    // std::cout<<joc;
    
    // Pentru make test
    Joc joc;
    std::cin>>joc;
    joc.calculDistante(false);
    joc.startJoc(std::cin, std::cout);
    
    return 0;
}