#ifndef __Server_H__
#define __Server_H__

#include <iostream>
#include <string>
#include <map>
#include <deque>
#include "Statistics.h"

class Sensor;

struct Record
{
    std::string type;
    std::string value;
    std::string unit;
    double number;
    double rangeMin;
    double rangeMax;
    bool alert;
    int lastCycle;
};

struct Threshold
{
    double min;
    double max;
};

class Server
{
private:
    bool consoleActive_;
    bool logActive_;
    bool dashboardActive_;
    bool webActive_;
    int nbReceived_;
    int nbAlerts_;
    int cycle_;
    int totalCycles_;

    std::map<std::string, int> counts_;
    std::map<std::string, Statistics> stats_;
    std::map<std::string, Threshold> thresholds_;
    std::map<int, Record> records_;
    std::deque<std::string> lastAlerts_;

    std::string currentDate() const;
    bool checkAlert(const Sensor &s);
    void displayDashboard() const;
    void exportWeb() const;

public:
    Server();
    Server(bool console, bool log);
    Server(const Server &unServer);
    virtual ~Server();
    Server& operator=(const Server &unServer);

    void registerSensor(const Sensor &s);
    void receiveData(const Sensor &s);
    void consoleWrite(const Sensor &s, bool alert) const;
    void fileWrite(const Sensor &s) const;
    void fileWrite(const std::string &fileName, const std::string &line) const;

    void beginCycle(int cycle, int totalCycles);
    void endCycle();

    void setThreshold(const std::string &type, double min, double max);
    void setConsole(bool active) { consoleActive_ = active; }
    void setLog(bool active) { logActive_ = active; }
    void setDashboard(bool active) { dashboardActive_ = active; }
    void setWeb(bool active) { webActive_ = active; }
    int getNbReceived() const { return nbReceived_; }
    int getNbAlerts() const { return nbAlerts_; }

    friend std::ostream& operator<<(std::ostream &flux, const Server &s);
};

#endif
