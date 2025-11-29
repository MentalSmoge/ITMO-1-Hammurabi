#include "SharedFunctions.h"
#include <stdlib.h>
int SharedFunctions::randInt(int min, int max) {
	return rand() % (max - min + 1) + min;
}