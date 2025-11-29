#include "CityStats.h"
#include <format>
#include "SharedFunctions.h"

std::string CityStats::getStats() {
	std::string s = "";
	_addStat(s, "Текущий раунд", round);
	if (population_just_died > 0) 
		_addStat(s, "Людей умерло от голода", population_just_died);
	if (population_just_gained > 0)
		_addStat(s, "Людей прибыло в город", population_just_gained);
	if (plague)
		_addStat(s, "Прошла чума и унесла половину населения");

	_addStat(s, "Текущее население", population);
	if (wheat_gained > 0) {
		_addStat(s, "Было собрано пшеницы", wheat_gained);
		_addStat(s, "Пшеницы с одного акра", wheat_per_acre);
	}
	if (wheat_rat_eaten > 0) {
		_addStat(s, "Крысы пожрали пшеницы", wheat_rat_eaten);
	}
	_addStat(s, "Бушелей пшеницы", wheat);
	_addStat(s, "Акров земли занимает город", acre);
	_addStat(s, "Цена одного акра", acre_price);
	return s;
}
void CityStats::generateAcrePrice() {
	acre_price = SharedFunctions::randInt(17, 26);
}

void CityStats::_addStat(std::string& s, std::string text, int number) {
	s.append(std::format("{}: {}\n", text, number));
}
void CityStats::_addStat(std::string& s, std::string text) {
	s.append(std::format("{}\n", text));
}
void CityStats::_addSaveStat(std::string& s, int text) {
	s.append(std::format("{}\n", text));
}

std::string CityStats::getSaveStats() {
	std::string s = "";
	_addSaveStat(s, round);
	_addSaveStat(s, population);
	_addSaveStat(s, wheat);
	_addSaveStat(s, acre);
	_addSaveStat(s, acre_price);
	_addSaveStat(s, total_died);
	_addSaveStat(s, total_population);
	return s;
}