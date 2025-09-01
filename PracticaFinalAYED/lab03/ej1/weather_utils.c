#include "weather_utils.h"

int min_mintemp(WeatherTable table){
    int result = table[0][0][0]._min_temp;

    for(unsigned int year=0;year<YEARS;year++){
        for(month_t month=0;month<=december;month++){
            for(unsigned int day=0;day<DAYS;day++){
                if(result > table[year][month][day]._min_temp){
                    result = table[year][month][day]._min_temp;
                }
            }
        }
    }
    return result;
}

void yearmaxtempmax(WeatherTable table, int array[]){
    int result;
    for(unsigned int year=0;year<YEARS;year++){
        result =table[year][0][0]._max_temp;
        for(month_t month=0;month<MONTHS;month++){
            for(unsigned int day=0;day<DAYS;day++){
                if(result < table[year][month][day]._max_temp){
                    result = table[year][month][day]._max_temp;
                }
            }
        }
        array[year] = result;
    }
}

void maxmonthrainfall(WeatherTable table, month_t array[YEARS]){
    unsigned int maxrainfall=0;
    unsigned int monthrainfall=0;
    month_t monthmaxrainfall=january;

    for(unsigned int year=0;year<YEARS;year++){
        for(month_t month=january;month<MONTHS;month++){
            for(unsigned int day=0;day<DAYS;day++){
                monthrainfall = monthrainfall + table[year][month][day]._rainfall;
            }
            if (maxrainfall < monthrainfall){
                maxrainfall = monthrainfall;
                monthmaxrainfall = month;
            }
            monthrainfall = 0;
        }
        array[year] = monthmaxrainfall;
        monthrainfall =0;
        maxrainfall =0;
        monthmaxrainfall=january;
    }

}