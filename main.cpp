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
class LibraryDesk {
private:
    double totalLateFee = 0.0;
    double totalWaiver = 0.0;
    double grandTotalPayable = 0.0;

public:
    void evaluateRequest(Waiver* req) {
        double lateFee = req->getLateFee();
        double waiver = req->amount();
        double totalPayable = lateFee - waiver;

        totalLateFee += lateFee;
        totalWaiver += waiver;
        grandTotalPayable += totalPayable;

        cout << "Reason        : " << req->getReason() << endl;
        cout << "Late Fee      : " << lateFee << endl;
        cout << "Waiver        : " << waiver << endl;
        cout << "Total Payable : " << totalPayable << endl;
        cout << "-----------------------------------" << endl;
    }

    void printGrandTotal() {
        cout << "=== GRAND TOTAL (ALL REQUESTS) ===" << endl;
        cout << "Total Late Fee      : " << totalLateFee << endl;
        cout << "Total Waiver        : " << totalWaiver << endl;
        cout << "Final Total Payable : " << grandTotalPayable << endl;
    }
};

int main() {
    int n;
    cout << "Enter number of waiver requests: ";
    while (!(cin >> n) || n <= 0 || n > 100) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter a valid number (1-100): ";
    }

    Waiver* requests[100];

    for (int i = 0; i < n; i++) {
        int choice;
        double lateFee;
        string reason;

        cout << "\n--- Request " << i + 1 << " ---" << endl;
        cout << "Select Waiver Type (1. Medical, 2. Festival, 3. Member): ";
        while (!(cin >> choice) || choice < 1 || choice > 3) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid choice! Enter 1, 2, or 3: ";
        }
        cin.ignore(1000, '\n');

        cout << "Enter Late Fee: ";
        while (!(cin >> lateFee) || lateFee < 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid amount! Enter a valid Late Fee: ";
        }
        cin.ignore(1000, '\n');

        cout << "Enter Reason: ";
        getline(cin, reason);

        if (choice == 1) {
            requests[i] = new MedicalWaiver(lateFee, reason);
        } else if (choice == 2) {
            requests[i] = new FestivalWaiver(lateFee, reason);
        } else {
            requests[i] = new MemberWaiver(lateFee, reason);
        }
    }

    LibraryDesk desk;
    cout << "\n=== Library Late Fee Waiver Decisions ===" << endl;
    for (int i = 0; i < n; i++) {
        desk.evaluateRequest(requests[i]);
        delete requests[i];
    }

    desk.printGrandTotal();

    return 0;
}



