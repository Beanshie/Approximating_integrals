#include <iostream>
#include <string>
#include "analysis_csv.h"

// spradzenie, czy zmienna istnieje
#ifndef FOLDER_DANYCH
// w razie ominięcia Cmake, stworzenie samemu pustej ścieżki
#define FOLDER_DANYCH ""
#endif

using namespace std;

int main()
{
    // zlepienie folderu na dane z nazwą pliku
    string path_stats = string(FOLDER_DANYCH) + "integration_statistics.csv";
    string path_mc = string(FOLDER_DANYCH) + "monte_carlo_points.csv";

    cout << endl
         << "ROZPOCZeCIE OBLICZEN" << endl;

    // clue, cały program
    save_statistics(path_stats);
    save_mc_points(path_mc);

    cout << "ZAKONCZENIE OBLICZEN" << endl;

    return 0;
}

// Karol Walczyszyn