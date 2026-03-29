// zabezpieczenie przed podwójną definicją
#ifndef CALCULATIONS_H
#define CALCULATIONS_H
// deklaracja tablicy dynamicznej
#include <vector>

// alias do funkcji w algorytmach
typedef double (*MathFunc)(double);

// struktura do przechowywania współrzędnych
struct Point
{
    double x;
    double y;
};

// funkcje
double simple_func(double x);
double complex_func(double x);

// algorytmy obliczania przybliżeń całek
double method_rect_left(MathFunc f, double a, double b, int n);
double method_rect_right(MathFunc f, double a, double b, int n);
double method_rect_middle(MathFunc f, double a, double b, int n);
double method_trapezoid(MathFunc f, double a, double b, int n);
double method_monte_carlo(MathFunc f, double a, double b, int n, double y_max, std::vector<Point> *out_points);
double method_simpson(MathFunc f, double a, double b, int n);

#endif