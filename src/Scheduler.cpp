#include "Scheduler.h"
#include "Server.h"
#include <algorithm>
#include <thread>
#include <chrono>

using namespace std;

Scheduler::Scheduler() : server_(NULL), tick_(1000)
{
}

Scheduler::Scheduler(Server *server, int tick) : server_(server), tick_(tick)
{
}

Scheduler::Scheduler(const Scheduler &unScheduler)
    : server_(unScheduler.server_), tick_(unScheduler.tick_)
{
    vector<Sensor*>::const_iterator it;
    for (it = unScheduler.sensors_.begin(); it != unScheduler.sensors_.end(); it++)
        sensors_.push_back((*it)->clone());
}

Scheduler::~Scheduler()
{
    clear();
}

Scheduler& Scheduler::operator=(const Scheduler &unScheduler)
{
    if (this != &unScheduler)
    {
        clear();
        server_ = unScheduler.server_;
        tick_ = unScheduler.tick_;

        vector<Sensor*>::const_iterator it;
        for (it = unScheduler.sensors_.begin(); it != unScheduler.sensors_.end(); it++)
            sensors_.push_back((*it)->clone());
    }
    return *this;
}

void Scheduler::clear()
{
    for (unsigned int i = 0; i < sensors_.size(); i++)
        delete sensors_[i];
    sensors_.clear();
}

void Scheduler::addSensor(Sensor *s)
{
    if (s != NULL)
    {
        sensors_.push_back(s);
        if (server_ != NULL)
            server_->registerSensor(*s);
    }
}

void Scheduler::simulation(int nbCycles)
{
    for (int cycle = 1; cycle <= nbCycles; cycle++)
    {
        if (server_ != NULL)
            server_->beginCycle(cycle, nbCycles);

        for_each(sensors_.begin(), sensors_.end(), [](Sensor *s) { s->update(); });

        if (server_ != NULL)
            server_->endCycle();

        this_thread::sleep_for(chrono::milliseconds(tick_));
    }
}

ostream& operator<<(ostream &flux, const Scheduler &s)
{
    flux << "Scheduler : " << s.sensors_.size() << " capteur(s), cycle de "
         << s.tick_ << " ms" << endl;

    vector<Sensor*>::const_iterator it;
    for (it = s.sensors_.begin(); it != s.sensors_.end(); it++)
        flux << "  - #" << (*it)->getId() << " " << (*it)->getType()
             << " (mesure tous les " << (*it)->getPeriod() << " cycles)" << endl;

    return flux;
}
