#ifndef __Temperature_H__
#define __Temperature_H__

#include "SensorTemplate.h"

class Temperature : public SensorTemplate<float>
{
public:
    Temperature();
    Temperature(Server *server, int period);
    virtual ~Temperature() {}

    virtual void generate() override;
    virtual std::string getUnit() const override { return "C"; }
    virtual Sensor* clone() const override { return new Temperature(*this); }
};

#endif
