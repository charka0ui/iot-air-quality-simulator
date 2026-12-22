#include "Light.h"

using namespace std;

Light::Light() : SensorTemplate<bool>("Light", NULL, 1, 0.0, 1.0)
{
}

Light::Light(Server *server, int period)
    : SensorTemplate<bool>("Light", server, period, 0.0, 1.0)
{
}

void Light::generate()
{
    bernoulli_distribution distrib(0.7);
    value_ = distrib(generator_);
}

string Light::getValue() const
{
    if (value_)
        return "ON";
    return "OFF";
}
