#include "RNGInRound.h"

RNGInRound::RNGInRound() :
	wheat_from_acre(SharedFunctions::randInt(1, 6)),
	wheat_rat_eaten(SharedFunctions::randInt(0, 7)), // потом делится на 100
	plague(SharedFunctions::randInt(0, 100) < 15) // 15% шанс
{
}