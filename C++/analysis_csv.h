// zabezpieczenie przed podwójną definicją
#ifndef ANALYSIS_CSV_H
#define ANALYSIS_CSV_H

#include <string>

void save_statistics(std::string filename);
void save_mc_points(std::string filename);

#endif