#pragma once
#include <ctime>
#include <cstdlib>
using namespace std;

static void initRandom() {
	srand(static_cast<unsigned int>(time(nullptr)));
}
static int generateRandomInRange(int min, int max) {
	return rand() % (max - min + 1) + min;
}
