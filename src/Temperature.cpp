#include "Temperature.h"
#include <cmath>

using namespace std;

Temperature::Temperature() : SensorTemplate<float>("Temperature", NULL, 1, 18.0, 26.0)
{
}

Temperature::Temperature(Server *server, int period)
    : SensorTemplate<float>("Temperature", server, period, 18.0, 26.0)
{
}

void Temperature::generate()
{
    uniform_real_distribution<float> distrib((float)rangeMin_, (float)rangeMax_);
    value_ = round(distrib(generator_) * 10.0f) / 10.0f;
}
