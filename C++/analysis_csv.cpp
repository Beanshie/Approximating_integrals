#include "analysis_csv.h"
#include "calculations.h"
// pliki
#include <fstream>
#include <iostream>
// zegar
#include <chrono>
// matma
#include <cmath>
// zaokrąglanie
#include <iomanip>
// tablica dynamiczna
#include <vector>

using namespace std;

// stałe zmienne, wartości faktyczne funkcji do porównania
const double EXACT_SIMPLE = 7.5;
const double EXACT_COMPLEX = (-1.0 / 15.0) * cos(60.0) + (1.0 / 900.0) * sin(60.0) + 6.0;

void save_statistics(string filename)
{
    // rozpoczęcie zapisywania do pliku
    ofstream out_file(filename.c_str());
    out_file << "Function;Algorithm;Samples_N;Value;Error;Time_us\n";

    // nasze wartości do sprawdzania
    int sample_counts[] = {10, 25, 50, 100, 250, 500, 1000, 5000, 10000, 50000, 100000};
    int num_sample_counts = 11;

    // definicja zmiennych do mierzenia czasu
    chrono::high_resolution_clock::time_point start, end;
    double result, error;
    long long time_us;

    // główna pętla funkcji
    for (int i = 0; i < num_sample_counts; i++)
    {
        int n = sample_counts[i];

        //
        // FUNKCJA PROSTA
        //

        // PROSTOKĄTY LEWE
        // rozpoczęcie mierzenia
        start = chrono::high_resolution_clock::now();
        // zapisanie wyniku funkcji
        result = method_rect_left(simple_func, 0.0, 3.0, n);
        // zakończenie pomiaru
        end = chrono::high_resolution_clock::now();
        // zapis czasu i tłumaczenie na "ludzki" (mikro, nie nano, goła liczba)
        time_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
        // błąd
        error = fabs(EXACT_SIMPLE - result);
        // zapis, format dziesiętny, precyzja 8 miejsc po przecinku
        out_file << "Simple;Rect_Left;" << n << ";" << fixed << setprecision(8) << result << ";" << error << ";" << time_us << "\n";

        // PROSTOKĄTY PRAWE
        start = chrono::high_resolution_clock::now();
        result = method_rect_right(simple_func, 0.0, 3.0, n);
        end = chrono::high_resolution_clock::now();
        time_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
        error = fabs(EXACT_SIMPLE - result);
        out_file << "Simple;Rect_Right;" << n << ";" << fixed << setprecision(8) << result << ";" << error << ";" << time_us << "\n";

        // PROSTOKĄTY ŚRODKOWE
        start = chrono::high_resolution_clock::now();
        result = method_rect_middle(simple_func, 0.0, 3.0, n);
        end = chrono::high_resolution_clock::now();
        time_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
        error = fabs(EXACT_SIMPLE - result);
        out_file << "Simple;Rect_Middle;" << n << ";" << fixed << setprecision(8) << result << ";" << error << ";" << time_us << "\n";

        // TRAPEZY
        start = chrono::high_resolution_clock::now();
        result = method_trapezoid(simple_func, 0.0, 3.0, n);
        end = chrono::high_resolution_clock::now();
        time_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
        error = fabs(EXACT_SIMPLE - result);
        out_file << "Simple;Trapezoid;" << n << ";" << fixed << setprecision(8) << result << ";" << error << ";" << time_us << "\n";

        // MONTE CARLO
        start = chrono::high_resolution_clock::now();
        // y max 4
        result = method_monte_carlo(simple_func, 0.0, 3.0, n, 4.0, NULL);
        end = chrono::high_resolution_clock::now();
        time_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
        error = fabs(EXACT_SIMPLE - result);
        out_file << "Simple;Monte_Carlo;" << n << ";" << fixed << setprecision(8) << result << ";" << error << ";" << time_us << "\n";

        // SIMPSON
        start = chrono::high_resolution_clock::now();
        result = method_simpson(simple_func, 0.0, 3.0, n);
        end = chrono::high_resolution_clock::now();
        time_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
        error = fabs(EXACT_SIMPLE - result);
        out_file << "Simple;Simpson;" << n << ";" << fixed << setprecision(8) << result << ";" << error << ";" << time_us << "\n";

        //
        // FUNKCJA ZŁOŻONA
        //

        // PROSTOKĄTY PRAWE
        start = chrono::high_resolution_clock::now();
        result = method_rect_left(complex_func, 0.0, 2.0, n);
        end = chrono::high_resolution_clock::now();
        time_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
        error = fabs(EXACT_COMPLEX - result);
        out_file << "Complex;Rect_Left;" << n << ";" << fixed << setprecision(8) << result << ";" << error << ";" << time_us << "\n";

        // 2. PROSTOKATY LEWE
        start = chrono::high_resolution_clock::now();
        result = method_rect_right(complex_func, 0.0, 2.0, n);
        end = chrono::high_resolution_clock::now();
        time_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
        error = fabs(EXACT_COMPLEX - result);
        out_file << "Complex;Rect_Right;" << n << ";" << fixed << setprecision(8) << result << ";" << error << ";" << time_us << "\n";

        // 3. PROSTOKĄTY SRODKOWE
        start = chrono::high_resolution_clock::now();
        result = method_rect_middle(complex_func, 0.0, 2.0, n);
        end = chrono::high_resolution_clock::now();
        time_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
        error = fabs(EXACT_COMPLEX - result);
        out_file << "Complex;Rect_Middle;" << n << ";" << fixed << setprecision(8) << result << ";" << error << ";" << time_us << "\n";

        // TRAPEZY
        start = chrono::high_resolution_clock::now();
        result = method_trapezoid(complex_func, 0.0, 2.0, n);
        end = chrono::high_resolution_clock::now();
        time_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
        error = fabs(EXACT_COMPLEX - result);
        out_file << "Complex;Trapezoid;" << n << ";" << fixed << setprecision(8) << result << ";" << error << ";" << time_us << "\n";

        // MONTE CARLO
        start = chrono::high_resolution_clock::now();
        // y max 6
        result = method_monte_carlo(complex_func, 0.0, 2.0, n, 6.0, NULL);
        end = chrono::high_resolution_clock::now();
        time_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
        error = fabs(EXACT_COMPLEX - result);
        out_file << "Complex;Monte_Carlo;" << n << ";" << fixed << setprecision(8) << result << ";" << error << ";" << time_us << "\n";

        // SIMPSON
        start = chrono::high_resolution_clock::now();
        result = method_simpson(complex_func, 0.0, 2.0, n);
        end = chrono::high_resolution_clock::now();
        time_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
        error = fabs(EXACT_COMPLEX - result);
        out_file << "Complex;Simpson;" << n << ";" << fixed << setprecision(8) << result << ";" << error << ";" << time_us << "\n";
    }
    cout << "Pomiary zapisane do: " << filename << endl;
}

void save_mc_points(string filename)
{
    // rozpoczęcie zapisu
    ofstream out_file(filename.c_str());
    out_file << "Category;X;Y;Hit\n";

    // utworzenie tablicy na punkty
    vector<Point> raw_points;

    // WYWOŁANIE FUNKCJI, 60 punktów
    method_monte_carlo(simple_func, 0.0, 3.0, 60, 4.0, &raw_points);
    // określenie trafień i zapis
    // size t do tego żeby nie było warninga przy .size()
    for (size_t i = 0; i < raw_points.size(); i++)
    {
        int hit = 0;
        if (raw_points[i].y <= simple_func(raw_points[i].x))
        {
            hit = 1;
        }
        out_file << "Simple;" << raw_points[i].x << ";" << raw_points[i].y << ";" << hit << "\n";
    }
    raw_points.clear();

    // WYWOŁANIE FUNKCJI, 600 punktów
    method_monte_carlo(complex_func, 0.0, 2.0, 600, 6.0, &raw_points);
    for (size_t i = 0; i < raw_points.size(); i++)
    {
        int hit = 0;
        if (raw_points[i].y <= complex_func(raw_points[i].x))
        {
            hit = 1;
        }
        out_file << "Complex;" << raw_points[i].x << ";" << raw_points[i].y << ";" << hit << "\n";
    }

    cout << "Punkty Monte Carlo zapisane do: " << filename << endl;
}