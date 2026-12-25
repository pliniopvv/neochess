#ifndef __FUNCTIONS_HPP__
#define __FUNCTIONS_HPP__

#include "types.hpp"

void DrawVersion(const int W, const int H);

void ShowMessageDialog(const char* title, const char* msg);

void MakeTown(Circle c, std::string name);
std::vector<Town>* getTowns();
void SystemPlotTown();

Player* getPlayer();
void SystemPlotPlayer();
void SystemMovimentPlayer();

void MakeHuman(std::string n, Circle c, int vel, Authority auth) ;
std::vector<Player>* getHumans();
void SystemPlotHumans();
void SystemMovimentHumans();

void SystemImGUICheck();

void InitSystemCursor();
void SystemCursor();
void SystemAngularPlayerMoviment();

#endif