#include "battery.h"

Battery::Battery(double capacity, double upper_limit, double lower_limit)
	: capacity(capacity), upper_limit(upper_limit), lower_limit(lower_limit)
{
}

double Battery::get_capacity() const
{
	return capacity;
}

double Battery::get_upper_limit() const
{
	return upper_limit;
}

double Battery::get_lower_limit() const
{
	return lower_limit;
}

double Battery::get_current_charge() const
{
    return current_charge;
}
