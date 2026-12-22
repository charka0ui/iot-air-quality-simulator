#ifndef __Sound_H__
#define __Sound_H__

#include "SensorTemplate.h"

class Sound : public SensorTemplate<int>
{
public:
    Sound();
    Sound(Server *server, int period);
    virtual ~Sound() {}

    virtual void generate() override;
    virtual std::string getUnit() const override { return "dB"; }
    virtual Sensor* clone() const override { return new Sound(*this); }
};

#endif
