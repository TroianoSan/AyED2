#ifndef WEATHERS_UTILS_H
#define WEATHERS_UTILS_H

#include <stdio.h>
#include "weather.h"
#include "array_helpers.h"

int min_mintemp(WeatherTable table);

void yearmaxtempmax(WeatherTable table, int array[]);

void maxmonthrainfall(WeatherTable table, month_t array[YEARS]);

#endif
