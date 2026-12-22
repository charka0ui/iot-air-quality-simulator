#include "Humidity.h"
#include <cmath>

using namespace std;

Humidity::Humidity() : SensorTemplate<float>("Humidity", NULL, 1, 30.0, 70.0)
{
}

Humidity::Humidity(Server *server, int period)
    : SensorTemplate<float>("Humidity", server, period, 30.0, 70.0)
{
}

void Humidity::generate()
{
    uniform_real_distribution<float> distrib((float)rangeMin_, (float)rangeMax_);
    value_ = round(distrib(generator_) * 10.0f) / 10.0f;
}
