#include "Server.h"
#include "Sensor.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cstdio>

using namespace std;

#define RESET  "\033[0m"
#define RED    "\033[31m"
#define GREEN  "\033[32m"
#define YELLOW "\033[33m"
#define CYAN   "\033[36m"
#define GREY   "\033[90m"
#define BOLD   "\033[1m"

Server::Server()
    : consoleActive_(true), logActive_(true), dashboardActive_(false), webActive_(false),
      nbReceived_(0), nbAlerts_(0), cycle_(0), totalCycles_(0)
{
    setThreshold("Temperature", 19, 25);
    setThreshold("Humidity", 35, 65);
    setThreshold("Sound", 0, 80);
}

Server::Server(bool console, bool log)
    : consoleActive_(console), logActive_(log), dashboardActive_(false), webActive_(false),
      nbReceived_(0), nbAlerts_(0), cycle_(0), totalCycles_(0)
{
    setThreshold("Temperature", 19, 25);
    setThreshold("Humidity", 35, 65);
    setThreshold("Sound", 0, 80);
}

Server::Server(const Server &unServer)
    : consoleActive_(unServer.consoleActive_), logActive_(unServer.logActive_),
      dashboardActive_(unServer.dashboardActive_), webActive_(unServer.webActive_),
      nbReceived_(unServer.nbReceived_), nbAlerts_(unServer.nbAlerts_),
      cycle_(unServer.cycle_), totalCycles_(unServer.totalCycles_),
      counts_(unServer.counts_), stats_(unServer.stats_), thresholds_(unServer.thresholds_),
      records_(unServer.records_), lastAlerts_(unServer.lastAlerts_)
{
}

Server::~Server()
{
}

Server& Server::operator=(const Server &unServer)
{
    if (this != &unServer)
    {
        consoleActive_ = unServer.consoleActive_;
        logActive_ = unServer.logActive_;
        dashboardActive_ = unServer.dashboardActive_;
        webActive_ = unServer.webActive_;
        nbReceived_ = unServer.nbReceived_;
        nbAlerts_ = unServer.nbAlerts_;
        cycle_ = unServer.cycle_;
        totalCycles_ = unServer.totalCycles_;
        counts_ = unServer.counts_;
        stats_ = unServer.stats_;
        thresholds_ = unServer.thresholds_;
        records_ = unServer.records_;
        lastAlerts_ = unServer.lastAlerts_;
    }
    return *this;
}

string Server::currentDate() const
{
    time_t now = time(NULL);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buffer);
}

void Server::setThreshold(const string &type, double min, double max)
{
    Threshold t;
    t.min = min;
    t.max = max;
    thresholds_[type] = t;
}

void Server::registerSensor(const Sensor &s)
{
    Record r;
    r.type = s.getType();
    r.value = "--";
    r.unit = s.getUnit();
    r.number = s.getRangeMin();
    r.rangeMin = s.getRangeMin();
    r.rangeMax = s.getRangeMax();
    r.alert = false;
    r.lastCycle = 0;
    records_[s.getId()] = r;
}

bool Server::checkAlert(const Sensor &s)
{
    map<string, Threshold>::const_iterator it = thresholds_.find(s.getType());
    if (it == thresholds_.end())
        return false;

    double v = s.getNumericValue();
    if (v >= it->second.min && v <= it->second.max)
        return false;

    nbAlerts_++;
    ostringstream os;
    os << "[" << currentDate().substr(11) << "] Capteur #" << s.getId() << " (" << s.getType()
       << ") : " << s.getValue() << " " << s.getUnit();
    if (v < it->second.min)
        os << " < " << it->second.min;
    else
        os << " > " << it->second.max;

    lastAlerts_.push_front(os.str());
    if (lastAlerts_.size() > 5)
        lastAlerts_.pop_back();
    return true;
}

void Server::receiveData(const Sensor &s)
{
    nbReceived_++;
    counts_[s.getType()]++;
    stats_[s.getType()].add(s.getNumericValue());
    bool alert = checkAlert(s);

    Record &r = records_[s.getId()];
    r.type = s.getType();
    r.value = s.getValue();
    r.unit = s.getUnit();
    r.number = s.getNumericValue();
    r.rangeMin = s.getRangeMin();
    r.rangeMax = s.getRangeMax();
    r.alert = alert;
    r.lastCycle = cycle_;

    if (consoleActive_ && !dashboardActive_)
        consoleWrite(s, alert);
    if (logActive_)
        fileWrite(s);
}

void Server::consoleWrite(const Sensor &s, bool alert) const
{
    cout << "[" << currentDate() << "] " << s;
    if (alert)
        cout << RED << "  /!\\ ALERTE" << RESET;
    cout << endl;
}

void Server::fileWrite(const Sensor &s) const
{
    string fileName = s.getType() + "_log.csv";

    ifstream test(fileName.c_str());
    bool newFile = !test.good();
    test.close();

    if (newFile)
        fileWrite(fileName, "Date;Id;Type;Valeur;Unite");

    string line = currentDate() + ";" + to_string(s.getId()) + ";" + s.getType()
                  + ";" + s.getValue() + ";" + s.getUnit();
    fileWrite(fileName, line);
}

void Server::fileWrite(const string &fileName, const string &line) const
{
    ofstream file(fileName.c_str(), ios::app);
    if (!file)
    {
        cerr << "Erreur : impossible d'ouvrir " << fileName << endl;
        return;
    }
    file << line << endl;
    file.close();
}

void Server::beginCycle(int cycle, int totalCycles)
{
    cycle_ = cycle;
    totalCycles_ = totalCycles;
    if (consoleActive_ && !dashboardActive_)
        cout << "----- Cycle " << cycle_ << " / " << totalCycles_ << " -----" << endl;
}

void Server::endCycle()
{
    if (dashboardActive_)
        displayDashboard();
    if (webActive_)
        exportWeb();
}

void Server::displayDashboard() const
{
    ostringstream os;
    os << "\033[2J\033[H";
    os << BOLD << CYAN << "=================== SERVEUR IoT - QUALITE DE L'AIR ==================="
       << RESET << endl;
    os << " Cycle " << cycle_ << " / " << totalCycles_ << "    " << currentDate()
       << "    Mesures : " << nbReceived_ << "    Alertes : " << nbAlerts_ << endl << endl;

    os << BOLD << left << setw(6) << " ID" << setw(14) << "Type" << setw(12) << "Valeur"
       << setw(24) << "Niveau" << "Etat" << RESET << endl;

    map<int, Record>::const_iterator it;
    for (it = records_.begin(); it != records_.end(); it++)
    {
        const Record &r = it->second;
        int width = 20;
        double ratio = 0;
        if (r.rangeMax > r.rangeMin)
            ratio = (r.number - r.rangeMin) / (r.rangeMax - r.rangeMin);
        if (ratio < 0) ratio = 0;
        if (ratio > 1) ratio = 1;
        int filled = (int)(ratio * width + 0.5);
        if (r.lastCycle == 0)
            filled = 0;

        string value = r.value;
        if (r.unit != "" && r.lastCycle != 0)
            value += " " + r.unit;

        const char *color = GREEN;
        string state = "OK";
        if (r.lastCycle == 0)
        {
            color = GREY;
            state = "en attente";
        }
        else if (r.alert)
        {
            color = RED;
            state = "ALERTE";
        }

        os << " #" << left << setw(4) << it->first << setw(14) << r.type << setw(12) << value
           << color << "[" << string(filled, '#') << string(width - filled, '.') << "]  "
           << state << RESET;
        if (r.lastCycle == cycle_ && cycle_ != 0)
            os << YELLOW << "  <- mesure recue" << RESET;
        os << endl;
    }

    os << endl << BOLD << " Statistiques par type" << RESET << endl;
    map<string, Statistics>::const_iterator st;
    for (st = stats_.begin(); st != stats_.end(); st++)
        os << "  - " << left << setw(12) << st->first << st->second << endl;

    os << endl << BOLD << " Dernieres alertes" << RESET << endl;
    if (lastAlerts_.empty())
        os << GREY << "  aucune alerte" << RESET << endl;
    for (unsigned int i = 0; i < lastAlerts_.size(); i++)
        os << RED << "  " << lastAlerts_[i] << RESET << endl;

    cout << os.str() << flush;
}

void Server::exportWeb() const
{
    ostringstream os;
    os << "updateDashboard({";
    os << "\"cycle\":" << cycle_ << ",\"total\":" << totalCycles_
       << ",\"date\":\"" << currentDate() << "\",\"received\":" << nbReceived_
       << ",\"alerts\":" << nbAlerts_ << ",\"sensors\":[";

    map<int, Record>::const_iterator it;
    for (it = records_.begin(); it != records_.end(); it++)
    {
        const Record &r = it->second;
        if (it != records_.begin())
            os << ",";
        os << "{\"id\":" << it->first << ",\"type\":\"" << r.type << "\",\"value\":\"" << r.value
           << "\",\"number\":" << r.number << ",\"unit\":\"" << r.unit
           << "\",\"min\":" << r.rangeMin << ",\"max\":" << r.rangeMax
           << ",\"alert\":" << (r.alert ? "true" : "false")
           << ",\"sent\":" << ((r.lastCycle == cycle_ && cycle_ != 0) ? "true" : "false") << "}";
    }

    os << "],\"stats\":[";
    map<string, Statistics>::const_iterator st;
    for (st = stats_.begin(); st != stats_.end(); st++)
    {
        if (st != stats_.begin())
            os << ",";
        os << "{\"type\":\"" << st->first << "\",\"count\":" << st->second.getCount()
           << ",\"min\":" << st->second.getMin() << ",\"max\":" << st->second.getMax()
           << ",\"avg\":" << st->second.getAverage() << "}";
    }

    os << "],\"lastAlerts\":[";
    for (unsigned int i = 0; i < lastAlerts_.size(); i++)
    {
        if (i > 0)
            os << ",";
        os << "\"" << lastAlerts_[i] << "\"";
    }
    os << "]});" << endl;

    ofstream file("data.tmp");
    if (!file)
        return;
    file << os.str();
    file.close();
    remove("data.js");
    rename("data.tmp", "data.js");
}

ostream& operator<<(ostream &flux, const Server &s)
{
    flux << "Server : " << s.nbReceived_ << " mesure(s) recue(s), " << s.nbAlerts_ << " alerte(s)"
         << " [console " << (s.consoleActive_ ? "ON" : "OFF")
         << ", logs " << (s.logActive_ ? "ON" : "OFF") << "]" << endl;

    map<string, Statistics>::const_iterator it;
    for (it = s.stats_.begin(); it != s.stats_.end(); it++)
        flux << "  - " << it->first << " : " << it->second << endl;

    return flux;
}
