#ifndef __SensorTemplate_H__
#define __SensorTemplate_H__

#include "Sensor.h"
#include <sstream>

template <class T>
class SensorTemplate : public Sensor
{
protected:
    T value_;

public:
    SensorTemplate() : Sensor(), value_() {}
    SensorTemplate(const std::string &type, Server *server, int period, double rangeMin, double rangeMax)
        : Sensor(type, server, period, rangeMin, rangeMax), value_() {}
    SensorTemplate(const SensorTemplate<T> &s) : Sensor(s), value_(s.value_) {}
    virtual ~SensorTemplate() {}

    SensorTemplate<T>& operator=(const SensorTemplate<T> &s)
    {
        if (this != &s)
        {
            Sensor::operator=(s);
            value_ = s.value_;
        }
        return *this;
    }

    T getRawValue() const { return value_; }

    virtual std::string getValue() const override
    {
        std::ostringstream os;
        os << value_;
        return os.str();
    }

    virtual double getNumericValue() const override
    {
        return static_cast<double>(value_);
    }
};

#endif
