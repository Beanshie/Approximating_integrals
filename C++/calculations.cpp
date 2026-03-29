#include "calculations.h"
#include <cmath>
#include <random>

using namespace std;

// FUNKCJA PROSTA
double simple_func(double x)
{
    return -0.5 * x * x + 2.0 * x + 1.0;
}

// FUNKCJA SKOMPLIKOWANA
double complex_func(double x)
{
    return x * sin(30.0 * x) + 3.0;
}

// METODA PROSTOKĄTÓW LEWYCH
double method_rect_left(MathFunc f, double a, double b, int n)
{
    double dx = (b - a) / n;
    double sum = 0.0;
    for (int i = 0; i < n; i++)
    {
        sum += f(a + i * dx);
    }
    return sum * dx;
}

// METODA PROSTOKĄTÓW PRAWYCH
double method_rect_right(MathFunc f, double a, double b, int n)
{
    double dx = (b - a) / n;
    double sum = 0.0;
    for (int i = 1; i <= n; i++)
    {
        sum += f(a + i * dx);
    }
    return sum * dx;
}

// METODA PROSTOKĄTÓW ŚRODKOWYCH
double method_rect_middle(MathFunc f, double a, double b, int n)
{
    double dx = (b - a) / n;
    double sum = 0.0;
    for (int i = 0; i < n; i++)
    {
        sum += f(a + (i + 0.5) * dx);
    }
    return sum * dx;
}

// METODA TRAPEZÓW
double method_trapezoid(MathFunc f, double a, double b, int n)
{
    double dx = (b - a) / n;
    double sum = 0.0;
    // każdy punkt jest liczony dwa razy, więc 1/2 * 2 = 1
    for (int i = 1; i < n; i++)
    {
        sum += f(a + i * dx);
    }
    // skrajne są pojedyńczo liczone, więc dzielimy przez 2
    sum += (f(a) + f(b)) / 2.0;
    return sum * dx;
}

// METODA MONTE CARLO
double method_monte_carlo(MathFunc f, double a, double b, int n, double y_max, vector<Point> *out_points)
{
    // stworzenie maszyny losującej, lepsza niż rand, tworzymy raz dzięki static
    static random_device rd;
    static mt19937 gen(rd());
    // zakres strzałów na x
    uniform_real_distribution<double> distX(a, b);
    // zakres strzałów na y
    uniform_real_distribution<double> distY(0.0, y_max);

    int hits = 0;
    for (int i = 0; i < n; i++)
    {
        double px = distX(gen);
        double py = distY(gen);

        if (out_points != NULL)
        {
            // stworzenie pudełka
            Point p;
            p.x = px;
            p.y = py;
            // dodanie pudełka do tablicy
            out_points->push_back(p);
        }

        if (py <= f(px))
        {
            hits++;
        }
    }

    double total_area = (b - a) * y_max;
    return total_area * ((double)hits / n);
}

// METODA SIMPSONA
double method_simpson(MathFunc f, double a, double b, int n)
{
    // metoda simpsona wymaga parzystej liczby przedziałów
    if (n % 2 != 0)
    {
        n++;
    }

    // szeorkość przedziału
    double h = (b - a) / n;
    // suma na krańcach
    double sum = f(a) + f(b);

    for (int i = 1; i < n; i++)
    {
        double x = a + i * h;
        if (i % 2 == 0)
        {
            sum += 2.0 * f(x); // punkty parzyste mnożymy przez 2 (krańce parabol)
        }
        else
        {
            sum += 4.0 * f(x); // punkty nieparzyste mnożymy przez 4 (wierzchołki parabol)
        }
    }

    return sum * (h / 3.0); // wzór Simpsona mnoży całość przez h/3
}