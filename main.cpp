#include <iostream>
#include <string>
using namespace std;

class Waiver {
protected:
    double lateFee;
    string reason;
    const double maxWaiver;

public:
    Waiver(double fee, string r) : lateFee(fee), reason(r), maxWaiver(500.0) {}

    virtual double amount() {
        return 0.0;
    }

    double getLateFee() { return lateFee; }
    string getReason() { return reason; }

    virtual ~Waiver() {}
};

class MedicalWaiver : public Waiver {
public:
    MedicalWaiver(double fee, string r) : Waiver(fee, r) {}

    double amount() override {
        return (lateFee > maxWaiver) ? maxWaiver : lateFee;
    }
};

class FestivalWaiver : public Waiver {
public:
    FestivalWaiver(double fee, string r) : Waiver(fee, r) {}

    double amount() override {
        double waiver = lateFee * 0.50;
        return (waiver > maxWaiver) ? maxWaiver : waiver;
    }
};

class MemberWaiver : public Waiver {
public:
    MemberWaiver(double fee, string r) : Waiver(fee, r) {}

    double amount() override {
        double waiver = lateFee * 0.25;
        return (waiver > maxWaiver) ? maxWaiver : waiver;
    }
};

