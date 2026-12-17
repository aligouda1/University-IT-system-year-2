#include <fstream>
#include <iostream>
#include <string>
#include "Organizer.h"
using namespace std;

bool Organizer::loadInputFile(string filename) {
    ifstream file(filename.c_str());
    if (!file.is_open()) {
        cout << "Cannot open file: " << filename << endl;
        return false;
    }

    // locations
    file >> numLocations;
    locations.initLocations(numLocations);
    for (int i = 1; i <= numLocations; i++) {
        string name;
        file >> name;
        locations.setLocation(i, name);
    }

    // problem codes (row number = PC)
    int K;
    file >> K;
    for (int i = 1; i <= K; i++) {
        ProblemCode* p = new ProblemCode;
        p->PC = i;
        file >> p->category >> p->duration;
        problemTable.enqueue(p);
    }

    // technicians: all ST first, then GT
    file >> numST >> numGT;
    int id = 1;
    for (int i = 0; i < numST; i++) {
        Technician* tech = new Technician(id++, ST);
        AllTechs.enqueue(tech);
        itUnit.addFreeTechnician(tech);
    }
    for (int i = 0; i < numGT; i++) {
        Technician* tech = new Technician(id++, GT);
        AllTechs.enqueue(tech);
        itUnit.addFreeTechnician(tech);
    }

    // requests
    int R;
    file >> R;
    for (int i = 0; i < R; i++) {
        string typeStr;
        int qt, rid, lid, pc, pr = 0;
        file >> typeStr >> qt >> rid >> lid >> pc;
        TicketType type = NR;
        if (typeStr == "SR") type = SR;
        else if (typeStr == "UR") {
            type = UR;
            file >> pr;
        }
        Ticket* t = new Ticket(rid, qt, lid, type, pc, pr);
        All_Requests.enqueue(t);
        Registry.enqueue(t);
    }

    // cancellations
    int C;
    file >> C;
    for (int i = 0; i < C; i++) {
        int ct, rid;
        file >> ct >> rid;
        All_Cancellations.enqueue(new CancellationRecord(ct, rid));
    }

    if (file.fail()) {
        cout << "Input file has a wrong format" << endl;
        return false;
    }
    return true;
}
