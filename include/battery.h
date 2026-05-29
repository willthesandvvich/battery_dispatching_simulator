#include <stdio.h>
#include <random>
#ifndef BATTERY_H
#define BATTERY_H

class Battery
{
    public:
        Battery(double capacity, double upper_limit, double lower_limit);
        double get_capacity() const;
        double get_upper_limit() const;
        double get_lower_limit() const;
        double get_current_charge() const;

    private:
        double capacity;
        double upper_limit;
        double lower_limit;
        double current_charge = capacity * ((rand() % 100) / 100.0); 
};
/*  */

#endif // BATTERY_H