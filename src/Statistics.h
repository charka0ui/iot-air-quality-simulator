#ifndef __Statistics_H__
#define __Statistics_H__

#include <iostream>

class Statistics
{
private:
    int count_;
    double min_;
    double max_;
    double sum_;

public:
    Statistics();
    Statistics(const Statistics &uneStat);
    virtual ~Statistics();
    Statistics& operator=(const Statistics &uneStat);

    void add(double value);

    int getCount() const { return count_; }
    double getMin() const { return min_; }
    double getMax() const { return max_; }
    double getAverage() const;

    friend std::ostream& operator<<(std::ostream &flux, const Statistics &s);
};

#endif
