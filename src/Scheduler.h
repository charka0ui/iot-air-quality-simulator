#ifndef __Scheduler_H__
#define __Scheduler_H__

#include <iostream>
#include <vector>
#include "Sensor.h"

class Server;

class Scheduler
{
private:
    std::vector<Sensor*> sensors_;
    Server *server_;
    int tick_;

    void clear();

public:
    Scheduler();
    Scheduler(Server *server, int tick);
    Scheduler(const Scheduler &unScheduler);
    virtual ~Scheduler();
    Scheduler& operator=(const Scheduler &unScheduler);

    void addSensor(Sensor *s);
    void simulation(int nbCycles);

    int getNbSensors() const { return (int)sensors_.size(); }

    friend std::ostream& operator<<(std::ostream &flux, const Scheduler &s);
};

#endif
