#ifndef __Light_H__
#define __Light_H__

#include "SensorTemplate.h"

class Light : public SensorTemplate<bool>
{
public:
    Light();
    Light(Server *server, int period);
    virtual ~Light() {}

    virtual void generate() override;
    virtual std::string getValue() const override;
    virtual std::string getUnit() const override { return ""; }
    virtual Sensor* clone() const override { return new Light(*this); }
};

#endif
