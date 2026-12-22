#ifndef __Humidity_H__
#define __Humidity_H__

#include "SensorTemplate.h"

class Humidity : public SensorTemplate<float>
{
public:
    Humidity();
    Humidity(Server *server, int period);
    virtual ~Humidity() {}

    virtual void generate() override;
    virtual std::string getUnit() const override { return "%"; }
    virtual Sensor* clone() const override { return new Humidity(*this); }
};

#endif
