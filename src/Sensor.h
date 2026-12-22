#ifndef __Sensor_H__
#define __Sensor_H__

#include <iostream>
#include <string>
#include <random>

class Server;

class Sensor
{
protected:
    int id_;
    std::string type_;
    Server *server_;
    int period_;
    int counter_;
    double rangeMin_;
    double rangeMax_;

    static int nbSensors_;
    static std::mt19937 generator_;

public:
    Sensor();
    Sensor(const std::string &type, Server *server, int period, double rangeMin, double rangeMax);
    Sensor(const Sensor &unSensor);
    virtual ~Sensor();
    Sensor& operator=(const Sensor &unSensor);

    void update();
    virtual void execute();

    virtual void generate() = 0;
    virtual std::string getValue() const = 0;
    virtual double getNumericValue() const = 0;
    virtual std::string getUnit() const = 0;
    virtual Sensor* clone() const = 0;

    int getId() const { return id_; }
    std::string getType() const { return type_; }
    int getPeriod() const { return period_; }
    double getRangeMin() const { return rangeMin_; }
    double getRangeMax() const { return rangeMax_; }
    static int getNbSensors() { return nbSensors_; }

    friend std::ostream& operator<<(std::ostream &flux, const Sensor &s);
};

#endif
