#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include <iostream>
#include <fstream>
#include "Server.h"
#include "Scheduler.h"
#include "Temperature.h"
#include "Humidity.h"
#include "Sound.h"
#include "Light.h"

using namespace std;

void activerCouleurs()
{
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | 0x0004);
#endif
}

int main()
{
    activerCouleurs();

    int mode = 1;
    char web = 'n';
    int nbCycles = 20;

    cout << "=== Simulateur IoT - Qualite de l'air ===" << endl;
    cout << "Mode d'affichage (1 = texte, 2 = tableau de bord) : ";
    if (!(cin >> mode) || (mode != 1 && mode != 2))
        mode = 1;
    cout << "Activer le tableau de bord web (o/n) : ";
    if (!(cin >> web))
        web = 'n';
    cout << "Nombre de cycles (1 cycle = 1 seconde) : ";
    if (!(cin >> nbCycles) || nbCycles < 1)
        nbCycles = 20;

    Server server(true, true);
    server.setDashboard(mode == 2);
    server.setWeb(web == 'o' || web == 'O');

    Scheduler scheduler(&server, 1000);

    scheduler.addSensor(new Temperature(&server, 2));
    scheduler.addSensor(new Temperature(&server, 4));
    scheduler.addSensor(new Humidity(&server, 3));
    scheduler.addSensor(new Sound(&server, 1));
    scheduler.addSensor(new Light(&server, 5));

    if (web == 'o' || web == 'O')
        cout << "Ouvrez le fichier dashboard.html dans un navigateur." << endl;
    cout << endl << scheduler << endl;

    scheduler.simulation(nbCycles);

    Scheduler copie(scheduler);
    cout << endl << "Copie du scheduler :" << endl << copie;

    cout << endl << server << endl;

    ofstream file("server_state.log");
    if (file)
    {
        file << server << endl << scheduler;
        file.close();
        cout << "Etat du serveur enregistre dans server_state.log" << endl;
    }

    return 0;
}
