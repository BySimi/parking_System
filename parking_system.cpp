#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <ctime>
#include <string>
using namespace std;


class ParkingException : public exception {
public:
    virtual const char* what() const noexcept override {
        return "Parking Error";
    }
};

class NoSlot : public ParkingException {
public:
    const char* what() const noexcept override {
        return "No slot available! Vehicle added to waiting queue.";
    }
};

class InvalidTicket : public ParkingException {
public:
    const char* what() const noexcept override {
        return "Invalid ticket ID! Please check and try again.";
    }
};

class Overstay : public ParkingException {
    double fine;
public:
    explicit Overstay(double f) : fine(f) {}
    const char* what() const noexcept override {
        return "Overstay detected! Fine has been applied.";
    }
    double getFine() const { return fine; }
};


class Vehicle {
protected:
    string number;   
    string type;     
public:
    Vehicle(const string& n, const string& t) : number(n), type(t) {}
    virtual ~Vehicle() {}

    string getNumber() const { return number; }
    string getType()   const { return type;   }

    virtual void display() const {
        cout << "Vehicle [" << type << "] : " << number;
    }
};

class Bike : public Vehicle {
public:
    explicit Bike(const string& n) : Vehicle(n, "Small") {}
};

class Car : public Vehicle {
public:
    explicit Car(const string& n) : Vehicle(n, "Medium") {}
};

class Truck : public Vehicle {
public:
    explicit Truck(const string& n) : Vehicle(n, "Large") {}
};


struct Node {
    Vehicle* v;
    Node*    next;
    Node(Vehicle* veh, Node* nxt) : v(veh), next(nxt) {}
};

class VehicleList {
    Node* head;
public:
    VehicleList() : head(nullptr) {}

    void add(Vehicle* v) {
        head = new Node(v, head);
    }

    bool remove(const string& num) {
        Node *curr = head, *prev = nullptr;
        while (curr) {
            if (curr->v->getNumber() == num) {
                if (prev) prev->next = curr->next;
                else      head       = curr->next;
                delete curr;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    bool exists(const string& num) const {
        Node* curr = head;
        while (curr) {
            if (curr->v->getNumber() == num) return true;
            curr = curr->next;
        }
        return false;
    }

    void display() const {
        if (!head) { cout << "(no vehicles parked)\n"; return; }
        Node* curr = head;
        while (curr) {
            cout << curr->v->getNumber()
                 << " [" << curr->v->getType() << "]";
            if (curr->next) cout << " -> ";
            curr = curr->next;
        }
        cout << " -> NULL\n";
    }

    ~VehicleList() {
        Node* curr = head;
        while (curr) {
            Node* tmp = curr->next;
            delete curr;
            curr = tmp;
        }
    }
};


template <typename T>
int searchRecord(const vector<T>& arr, const T& key) {
    for (int i = 0; i < (int)arr.size(); i++)
        if (arr[i] == key) return i;
    return -1;
}

template <typename T>
void sortRecords(vector<T>& arr) {
    sort(arr.begin(), arr.end());
}


class ParkingSlot {
    int      id;
    string   size;
    Vehicle* vehicle;   
public:
    ParkingSlot(int i, const string& s) : id(i), size(s), vehicle(nullptr) {}

    bool     isAvailable()       const { return vehicle == nullptr; }
    string   getSize()           const { return size; }
    int      getID()             const { return id; }
    Vehicle* getVehicle()        const { return vehicle; }

    void assign(Vehicle* v) { vehicle = v; }

    void vacate() {
        delete vehicle;
        vehicle = nullptr;
    }

    string getVehicleNumber() const {
        return vehicle ? vehicle->getNumber() : "";
    }
};


class Ticket {
    int    id;
    string vehicleNum;
    int    slotID;
    time_t entryTime;
    time_t exitTime;
    bool   closed;

    static constexpr double RATE_PER_MIN = 2.0;
    static constexpr double OVERSTAY_MIN = 60.0;

public:
    Ticket(int i, const string& n, int s)
        : id(i), vehicleNum(n), slotID(s),
          entryTime(time(nullptr)), exitTime(0), closed(false) {}

    void close() {
        exitTime = time(nullptr);
        closed = true;
    }

    double baseBill() const {
        double mins = difftime(exitTime, entryTime) / 60.0;
        return mins * RATE_PER_MIN;
    }

    double overStayFine() const {
        double mins = difftime(exitTime, entryTime) / 60.0;
        if (mins > OVERSTAY_MIN)
            return (mins - OVERSTAY_MIN) * 5.0;
        return 0.0;
    }

    bool   isClosed() const { return closed; }
    int    getID()    const { return id; }
    string getNum()   const { return vehicleNum; }
    int    getSlot()  const { return slotID; }
};

class Admin {
    string name;
    string adminID;
public:
    Admin(const string& n, const string& id) : name(n), adminID(id) {}

    void printInfo() const {
        cout << "Admin: " << name << " (ID: " << adminID << ")\n";
    }

    void forceVacate(ParkingSlot& slot, VehicleList& list) {
        if (!slot.isAvailable()) {
            list.remove(slot.getVehicleNumber());
            slot.vacate();
            cout << "Slot " << slot.getID() << " forcibly cleared by admin.\n";
        }
    }
};



class ParkingSystem {
    vector<ParkingSlot> slots;
    vector<Ticket>      tickets;
    queue<Vehicle*>     waitingQueue;   
    stack<string>       recentExits;    
    VehicleList         activeVehicles; 
    int                 ticketCounter;

    ParkingSlot* findSlot(const string& size) {
        for (auto& s : slots)
            if (s.isAvailable() && s.getSize() == size)
                return &s;
        return nullptr;
    }

    Ticket* findTicket(int id) {
        for (auto& t : tickets)
            if (t.getID() == id) return &t;
        return nullptr;
    }

    void finaliseExit(Ticket& t, double bill, double fine) {
        cout << "[=] Total Charged: Rs." << (bill + fine) << "\n";
        for (auto& s : slots) {
            if (s.getID() == t.getSlot()) {
                activeVehicles.remove(s.getVehicleNumber());
                recentExits.push(s.getVehicleNumber());
                s.vacate();
                break;
            }
        }
        if (!waitingQueue.empty()) {
            Vehicle* next = waitingQueue.front();
            waitingQueue.pop();
            cout << "[~] Processing waiting vehicle: " << next->getNumber() << "\n";
            park(next);
        }
    }

public:
    ParkingSystem() : ticketCounter(1) {
        slots.emplace_back(1, "Small");
        slots.emplace_back(2, "Small");
        slots.emplace_back(3, "Medium");
        slots.emplace_back(4, "Medium");
        slots.emplace_back(5, "Large");
        slots.emplace_back(6, "Large");
    }

    void park(Vehicle* v) {
        if (activeVehicles.exists(v->getNumber())) {
            cout << "[!] Vehicle " << v->getNumber() << " is already parked.\n";
            delete v;
            return;
        }
        try {
            ParkingSlot* slot = findSlot(v->getType());
            if (!slot) throw NoSlot();

            slot->assign(v);
            activeVehicles.add(v);
            tickets.emplace_back(ticketCounter++, v->getNumber(), slot->getID());
            cout << "[+] Parked " << v->getNumber()
                 << " in Slot " << slot->getID()
                 << " | Ticket ID: " << ticketCounter - 1 << "\n";
        }
        catch (const NoSlot& e) {
            cout << "[!] " << e.what() << "\n";
            waitingQueue.push(v);
        }
    }

    void exitVehicle(int ticketID) {
        try {
            Ticket* t = findTicket(ticketID);
            if (!t || t->isClosed()) throw InvalidTicket();

            t->close();
            double bill = t->baseBill();
            double fine = t->overStayFine();

            cout << "[=] Base Bill: Rs." << bill << "\n";

            if (fine > 0)
                throw Overstay(fine);   

            finaliseExit(*t, bill, 0.0);
        }
        catch (const Overstay& e) {
            cout << "[!] " << e.what() << "  Fine: Rs." << e.getFine() << "\n";
            Ticket* t = findTicket(ticketID);
            if (t) finaliseExit(*t, t->baseBill(), e.getFine());
        }
        catch (const ParkingException& e) {
            cout << "[!] " << e.what() << "\n";
        }
    }

    void showSlots() const {
        cout << "\n--- Slot Status ---\n";
        for (const auto& s : slots)
            cout << "Slot " << s.getID()
                 << " [" << s.getSize() << "] : "
                 << (s.isAvailable() ? "FREE"
                                     : "OCCUPIED (" + s.getVehicleNumber() + ")")
                 << "\n";
    }

    void showVehicles() const {
        cout << "\n--- Parked Vehicles (Linked List) ---\n";
        activeVehicles.display();
    }

    void showRecentExits() const {
        cout << "\n--- Recent Exits (Stack order) ---\n";
        if (recentExits.empty()) { cout << "(none yet)\n"; return; }
        stack<string> tmp = recentExits;
        while (!tmp.empty()) { cout << tmp.top() << "\n"; tmp.pop(); }
    }

    void searchVehicle(const string& num) const {
        vector<string> nums;
        for (const auto& t : tickets) nums.push_back(t.getNum());
        int idx = searchRecord(nums, num);
        if (idx == -1) cout << "[!] " << num << " not found in records.\n";
        else           cout << "[+] Found " << num << " at ticket index " << idx << "\n";
    }

    void sortAndShowVehicles() {
        vector<string> nums;
        for (const auto& t : tickets) nums.push_back(t.getNum());
        sortRecords(nums);
        cout << "\n--- Sorted Vehicle Numbers ---\n";
        for (const auto& n : nums) cout << n << "\n";
    }

    void showWaiting() const {
        cout << "[i] Vehicles in waiting queue: " << waitingQueue.size() << "\n";
    }
};


int main() {
    ParkingSystem ps;
    Admin admin("Ravi Kumar", "ADM001");

    cout << "=== SMART PARKING MANAGEMENT SYSTEM ===\n";
    admin.printInfo();

    int ch;
    while (true) {
        cout << "\n1. Park Vehicle\n"
             << "2. Exit Vehicle (Ticket ID)\n"
             << "3. Show Slot Status\n"
             << "4. Show Parked Vehicles\n"
             << "5. Show Recent Exits\n"
             << "6. Sort Vehicle Numbers\n"
             << "7. Search Vehicle\n"
             << "8. Waiting Queue Size\n"
             << "0. Quit\nChoice: ";
        cin >> ch;

        if (ch == 0) break;

        if (ch == 1) {
            string num; int type;
            cout << "Vehicle Number: "; cin >> num;
            cout << "Type (1=Bike  2=Car  3=Truck): "; cin >> type;
            Vehicle* v = nullptr;
            if      (type == 1) v = new Bike(num);
            else if (type == 2) v = new Car(num);
            else if (type == 3) v = new Truck(num);
            else { cout << "[!] Invalid type.\n"; continue; }
            ps.park(v);
        }
        else if (ch == 2) { int id; cout << "Ticket ID: "; cin >> id; ps.exitVehicle(id); }
        else if (ch == 3) ps.showSlots();
        else if (ch == 4) ps.showVehicles();
        else if (ch == 5) ps.showRecentExits();
        else if (ch == 6) ps.sortAndShowVehicles();
        else if (ch == 7) { string n; cout << "Number: "; cin >> n; ps.searchVehicle(n); }
        else if (ch == 8) ps.showWaiting();
        else cout << "[!] Invalid choice.\n";
    }

    cout << "Goodbye.\n";
    return 0;
}