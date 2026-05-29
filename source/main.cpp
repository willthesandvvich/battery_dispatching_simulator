#include "battery.h"

#include <iostream>

int main()
{
    double capacity;
    double upper_limit;
    double lower_limit;

    std::cout << "Enter capacity: ";
    std::cin >> capacity;

    std::cout << "Enter upper limit: ";
    std::cin >> upper_limit;

    std::cout << "Enter lower limit: ";
    std::cin >> lower_limit;

    Battery battery(capacity, upper_limit, lower_limit);

    std::cout << "Battery created with capacity " << battery.get_capacity()
              << ", upper limit " << battery.get_upper_limit()
              << ", and lower limit " << battery.get_lower_limit() << '\n'
              << "Current charge: " << battery.get_current_charge() << '\n';

    return 0;
}
