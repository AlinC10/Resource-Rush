[![en](https://img.shields.io/badge/lang-en-red.svg)](https://github.com/AlinC10/Resource-Rush/blob/master/README.md)

# Resource Rush
- **OS:** WSL Ubuntu
- **IDE:** Visual Studio Code

## Compilare si Rulare
- `make` - compileaza si ruleaza toate testele din teste/input
- `make build` - doar compilare
- `make test5` - ruleaza doar testul 5
- `make test-all` - ruleaza toate testele (test1-test20)

## Organizare program
Programul este alcatuit din 6 parti:
- `fisier.h` / `.cpp` - contine functii pentru deschiderea fisierelor, a fost util pentru debugging
- `Jucator.h` / `.cpp` - contine clasa `Jucator` care contine proprietatile unui jucator / adversar:
    - pozitie pe harta;
    - numarul de puncte acumulat;
    - multiplicatorul;
    - daca are sau nu jump.

    Pe langa constructor si getteri, clasa mai contine si 2 metode:
    - `int miscare()` - se ocupa de colectarea resurselor de pe harta si de mutarea jucatorilor pe harta
    - `operator>>` - se ocupa de citirea informatiilor despre jucator

- `Patrat.h` / `.cpp` - contine clasa `Patrat` impreuna cu proprietatile:
    - valoare de pe acel patrat (F - fire, W - wall, E - empty, J - jump, D - double, T - triple, sau un numar cuprins intre 0-99);
    - distanta pana la cele 3 puncte importante (punct final, multiplicator 3x, multiplicator 2x);

    Ca si metode / functii folosite se gasesc:
    - `operator>>` - citire;
    - `void initializareDistante()` - initializeaza distanta catre toate punctele importante cu o valoare data sau, default, cu -1;
    - `bool compararePozitii()` - decide in ce casuta vecina sa se duca jucatorul pe traseul spre un punct important
    - `int getScore()` - da un scor pentru fiecare valoare de pe patrat, astfel incat sa nu folosesc prea multe if-uri pentru comparare

- `Harta.h` / `.cpp` - cea mai mare clasa dintre cele din aceasta tema, contine:
    - n, m - dimensiunile hartii
    - puncte importante - pozitia tuturor punctelor importante de pe harta
    - patrate - harta pe care se petrece actiunea jocului
    - hartaGoala - daca e true inseamna ca nu mai am nimic de colectat si pot sa ma duc la final

    Metode / Functii importante folosite:
    - `std::pair<std::vector<int>, std::vector<int>>miscariPosibile()` - returneaza directiile in care pot sa ma deplasez
    - `void BFS()` - parcurgerea in latime o folosesc pentru a calcula distanta de la punctele importante spre oricare alte puncte de pe harta, astfel incat sa stiu in ce directie sa ma duc in cazul in care ma vreau sa ajung la un multiplicator sau la final pe drumul cel mai scurt
    - `std::pair<int, int> BFSResurse()` - o parcurgere in latime adaptata pentru a gasi o resursa in cazul in care nu ma grabesc sa ajung la final si am colectat sau nu exista multiplicatori. Pentru a realiza parcurgerile in latime m-am folosit de cozi pentru a stoca pozitiile vecine in care ma pot deplasa in continuare, iar la fiecare pas scot prima pozitie si caut resurse (sau puncte apropiate pentru primul BFS). La acest `BFS` ma folosesc si de o matrice in care stochez pe fiecare pozitie curenta, pozitia anterioara, astfel incat cand gasesc o resursa utila sa pot face drumul inapoi sa stiu pe ce pozitie ar trebui sa ma pun la un anumit TICK
    - `bool pozitieValida()` - verifica conditiile din tema ca sa determina daca o pozitie e valida: nu poti trece si nici sari peste foc (deci daca am jump trebuie sa verific si pozitia din spatele unei sarituri ca sa nu fie foc), nu pot trece prin zid sau spatii empty si nu pot iesii din afara hartii
    - `std::string verificarePozitiiVecine()` - testeaza toate pozitiile din jurul punctului in care se afla jucatorul (inclusiv cu 2 pozitii peste, daca are jump) si determina care e cel mai bun punct vecin pe care se poate pozitiona. Daca nu exista un astfel de punct, se apeleaza BFSResurse() pentru a verifica mai departe si a-i da o pozitie vecina pe care sa se deplaseze

- `Joc.h` / `.cpp` - cuprinde:
    - numarul de runde
    - harta jocului
    - jucatorul controlat de cod si adversarul

    Metode folosite:
    - `void calculDistante()` - apeleaza `BFS` pentru toate punctele importabte
    - `std::pair<std::string, std::pair<int, int>> strategieMiscare()` - verifica care e prioritatea jucatorului intr-un TICK:
        - daca nu mai sunt suficiente puncte "fuge" spre final
        - daca exista multiplicator 3x se duce spre el
        - daca exista multiplicator 2x si nu mai exista 3x se duce spre
        - altfel are liber sa caute cele mai valoroase resurse (jump, daca nu are deja, si puncte);
        - in cazul in care nu mai exista puncte de colectat ar trebui sa se duca spre punctul final
    - `void startJoc()` - citeste input-urile adversarului din fisier pana nu mai exista si ofera un raspuns al jucatorului la fiecare TICK citit

- `main.cpp` - folosit pentru debugging (codul comentat) si pentru a apela functiile explicate din fisierele celelalte

## Descrierea programului
Programul se ocupa de citirea datelor din fisier si incearca sa ofere cel mai bun raspuns la conditiile in care se afla jucatorul astfel incat sa stranga destule puncte pentru a trece testele, a invinge adversarul si a ajunge la punctul final in numarul alocat de runde. Logica folosita pentru miscarea jucatorului se bazeaza pe Parcurgerea in Latime (BFS) pentru a calcula cele mai scurte drumuri spre resursele de pe harta. M-am folosit de STL-uri pentru a gestiona eficient structurile de date si memoria.
