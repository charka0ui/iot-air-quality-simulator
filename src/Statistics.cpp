#include "Statistics.h"
#include <iomanip>

using namespace std;

Statistics::Statistics() : count_(0), min_(0), max_(0), sum_(0)
{
}

Statistics::Statistics(const Statistics &uneStat)
    : count_(uneStat.count_), min_(uneStat.min_), max_(uneStat.max_), sum_(uneStat.sum_)
{
}

Statistics::~Statistics()
{
}

Statistics& Statistics::operator=(const Statistics &uneStat)
{
    if (this != &uneStat)
    {
        count_ = uneStat.count_;
        min_ = uneStat.min_;
        max_ = uneStat.max_;
        sum_ = uneStat.sum_;
    }
    return *this;
}

void Statistics::add(double value)
{
    if (count_ == 0)
    {
        min_ = value;
        max_ = value;
    }
    else
    {
        if (value < min_)
            min_ = value;
        if (value > max_)
            max_ = value;
    }
    sum_ += value;
    count_++;
}

double Statistics::getAverage() const
{
    if (count_ == 0)
        return 0;
    return sum_ / count_;
}

ostream& operator<<(ostream &flux, const Statistics &s)
{
    flux << fixed << setprecision(1)
         << "nb = " << s.count_ << ", min = " << s.min_
         << ", max = " << s.max_ << ", moyenne = " << s.getAverage();
    flux.unsetf(ios::fixed);
    flux << setprecision(6);
    return flux;
}
