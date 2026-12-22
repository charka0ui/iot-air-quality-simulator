#include "Sound.h"

using namespace std;

Sound::Sound() : SensorTemplate<int>("Sound", NULL, 1, 30.0, 90.0)
{
}

Sound::Sound(Server *server, int period)
    : SensorTemplate<int>("Sound", server, period, 30.0, 90.0)
{
}

void Sound::generate()
{
    uniform_int_distribution<int> distrib((int)rangeMin_, (int)rangeMax_);
    value_ = distrib(generator_);
}
