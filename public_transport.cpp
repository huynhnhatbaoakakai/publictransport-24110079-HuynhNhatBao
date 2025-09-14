#include <iostream>
#include <string>
#include <vector>
#include <typeinfo>
using namespace std;


class Vehicle {
protected:
    string route;    // tuyến đường (route)
    int capacity;    // sức chứa (capacity)
    string status;   // trạng thái: "On-time" / "Delayed"
public:
    // Constructor
    Vehicle(string r, int c, string st = "On-time")
        : route(r), capacity(c), status(st) {}

    // Virtual function -> cho ExpressBus override
    virtual double tinh(double distance) const {
        // default: time = distance / 40 km/h
        return distance / 40.0;
    }

    virtual void displayInfo() const {
        cout << "Vehicle Info:" << endl;
        cout << " - Route: " << route << endl;
        cout << " - Capacity: " << capacity << endl;
        cout << " - Status: " << status << endl;
    }

    string getStatus() const { return status; }
    string getRoute() const { return route; }
    int getCapacity() const { return capacity; }
};


class ExpressBus : public Vehicle {
private:
    double speed; // tốc độ cao hơn bus thường
public:
    // Constructor
    ExpressBus(string r, int c, double s, string st = "On-time")
        : Vehicle(r, c, st), speed(s) {}

    // Override travel time
    double tinh(double distance) const override {
        // Express bus faster: takes 20% less time
        return (distance / speed) * 0.8;
    }

    void displayInfo() const override {
        cout << "Express Bus Info:" << endl;
        cout << " - Route: " << route << endl;
        cout << " - Capacity: " << capacity << endl;
        cout << " - Status: " << status << endl;
        cout << " - Speed: " << speed << " km/h" << endl;
    }
};

// ===================== PASSENGER =====================
class Passenger {
private:
    string name;   // tên hành khách
    string id;     // mã hành khách
    vector<string> tickets; // vé đã đặt
public:
    // Constructor
    Passenger(string n, string i) : name(n), id(i) {}

    // book ticket
    void book(const string& route) {
        tickets.push_back(route);
        cout << name << " đã đặt vé cho tuyến " << route << endl;
    }

 
    void huyve(const string& route) {
        for (auto it = tickets.begin(); it != tickets.end(); ++it) {
            if (*it == route) {
                tickets.erase(it);
                cout << name << " đã hủy vé tuyến " << route << endl;
                return;
            }
        }
        cout << "Không tìm thấy vé." << endl;
    }

    void displayInfo() const {
        cout << "Passenger Info:" << endl;
        cout << " - Tên: " << name << endl;
        cout << " - ID: " << id << endl;
        cout << " - Vé đã đặt:" << endl;
        for (auto& t : tickets) {
            cout << "   * " << t << endl;
        }
    }
};


class Station {
private:
    string name;        // tên trạm
    string location;    // vị trí
    string type;        // bus / train
    vector<Vehicle*> schedules; 
public:
    // Constructor
    Station(string n, string l, string t) : name(n), location(l), type(t) {}

    // add schedule
    void themlich(Vehicle* v) {
        if (schedules.size() >= 10) {
            cout << "Lịch đã đầy." << endl;
            return;
        }
        schedules.push_back(v);
        cout << "Đã thêm xe vào lịch." << endl;
    }

    void displayInfo() const {
        cout << "Station Info:" << endl;
        cout << " - Tên: " << name << endl;
        cout << " - Vị trí: " << location << endl;
        cout << " - Type: " << type << endl;
        cout << " - Scheduled Vehicles:" << endl;
        for (auto v : schedules) {
            // note: typeid(*v).name() -> in ra kiểu runtime (ExpressBus / Vehicle)
            cout << "   Vehicle type: " << typeid(*v).name() << endl;
            v->displayInfo();
        }
    }
};


// note: main demo 100% generated for testing
int main() {
    // Normal vehicle
    Vehicle bus1("Route A", 40);
    bus1.displayInfo();
    cout << endl;

    // Express bus
    ExpressBus expBus("Route B", 30, 60.0);
    expBus.displayInfo();
    cout << "Travel time (100 km): " << expBus.tinh(100) << " h" << endl;
    cout << endl;

    // Passenger demo
    Passenger p1("Nguyen Van A", "P001");
    p1.book("Route A");
    p1.book("Route B");
    p1.displayInfo();
    cout << endl;

    // Cancel a ticket
    p1.huyve("Route A");
    p1.displayInfo();
    cout << endl;

    // Station demo
    Station s1("Central Station", "Downtown", "Bus");
    s1.themlich(&bus1);
    s1.themlich(&expBus);
    s1.displayInfo();

    return 0;
}
