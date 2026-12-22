#include "Sensor.h"
#include "Server.h"

using namespace std;

int Sensor::nbSensors_ = 0;
mt19937 Sensor::generator_(random_device{}());

Sensor::Sensor()
    : id_(++nbSensors_), type_("Default"), server_(NULL), period_(1), counter_(0),
      rangeMin_(0), rangeMax_(1)
{
}

Sensor::Sensor(const string &type, Server *server, int period, double rangeMin, double rangeMax)
    : id_(++nbSensors_), type_(type), server_(server), period_(period), counter_(0),
      rangeMin_(rangeMin), rangeMax_(rangeMax)
{
    if (period_ < 1)
        period_ = 1;
}

Sensor::Sensor(const Sensor &unSensor)
    : id_(++nbSensors_), type_(unSensor.type_), server_(unSensor.server_),
      period_(unSensor.period_), counter_(0),
      rangeMin_(unSensor.rangeMin_), rangeMax_(unSensor.rangeMax_)
{
}

Sensor::~Sensor()
{
}

Sensor& Sensor::operator=(const Sensor &unSensor)
{
    if (this != &unSensor)
    {
        type_ = unSensor.type_;
        server_ = unSensor.server_;
        period_ = unSensor.period_;
        counter_ = 0;
        rangeMin_ = unSensor.rangeMin_;
        rangeMax_ = unSensor.rangeMax_;
    }
    return *this;
}

void Sensor::update()
{
    counter_++;
    if (counter_ >= period_)
    {
        counter_ = 0;
        execute();
    }
}

void Sensor::execute()
{
    generate();
    if (server_ != NULL)
        server_->receiveData(*this);
}

ostream& operator<<(ostream &flux, const Sensor &s)
{
    flux << "Capteur #" << s.id_ << " (" << s.type_ << ") : " << s.getValue();
    if (s.getUnit() != "")
        flux << " " << s.getUnit();
    return flux;
}
