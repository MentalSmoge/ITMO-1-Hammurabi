#pragma once
#include <string>
#include "RNGInRound.h"
class CityStats {
public:
	std::string getStats();
	std::string getSaveStats();
	void generateAcrePrice();
	int round = 1;
	int population = 100;
	int wheat = 2800;
	int acre = 1000;
	int acre_price = 0;
	int population_just_died = 0;
	int population_just_gained = 0;
	bool plague = false;
	int wheat_gained = 0;
	int wheat_per_acre = 0;
	int wheat_rat_eaten = 0;
	int person_eat_wheat = 20;
	int total_died = 0;
	int total_population = 0;

private:
	void _addStat(std::string& s, std::string text, int number);
	void _addStat(std::string& s, std::string text);
	void _addSaveStat(std::string& s, int text);
};