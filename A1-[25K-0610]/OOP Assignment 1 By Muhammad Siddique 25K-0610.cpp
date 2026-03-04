#include <iostream>
#include <string>

using namespace std;

class Engine {
    private:
        string type, fuel, coolingSystem;
        int horsepower;
        double capacity;
        bool turbo;

    public:
        Engine() : type("Unknown"), fuel("Petrol"), coolingSystem("Air"), horsepower(0), capacity(0.0), turbo(false) {}
        Engine(string t, int h, string f, double c, bool tb) : type(t), horsepower(h), fuel(f), capacity(c), turbo(tb), coolingSystem("Liquid") {}
        
        void display() const { cout << "Engine: " << type << " " << horsepower << "HP" << endl; }
        void tuneEngine() { horsepower += 10; }
        void checkStatus() const { cout << "Engine Status: Optimal\n"; }
        void toggleTurbo() { turbo = !turbo; }
};

class Transmission {
    private:
        string type, driveType, brand;
        int gears;
        bool automatic;
        double ratio;

    public:
        Transmission() : type("Manual"), driveType("FWD"), brand("Generic"), gears(5), automatic(false), ratio(1.0) {}
        Transmission(string t, int g, bool a, string d, double r) : type(t), gears(g), automatic(a), driveType(d), ratio(r), brand("OEM") {}
        
        void display() const { cout << "Transmission: " << type << " (" << gears << " gears)" << endl; }
        void shiftGear(int g) { cout << "Shifted to gear " << g << endl; }
        void service() { cout << "Transmission fluid changed.\n"; }
        void checkEfficiency() const { cout << "Ratio: " << ratio << " is optimal.\n"; }
};

class Vehicle {
    private:
        int vehicleID; 
        string brand, model;
        int year;
        double price, mileage;
        bool approved;
        Engine engine;             
        Transmission transmission; 
        static int totalVehicles;

    public:
        Vehicle() : engine(), transmission() { vehicleID = 0; brand = "N/A"; model = "N/A"; year = 0; price = 0; mileage = 0; approved = false; totalVehicles++; }
        Vehicle(int id, string b, string m, int y, double p, double mil, Engine e, Transmission t) 
            : vehicleID(id), brand(b), model(m), year(y), price(p), mileage(mil), approved(false), engine(e), transmission(t) { totalVehicles++; }
        
        Vehicle(const Vehicle& v) : engine(v.engine), transmission(v.transmission) {
            vehicleID = v.vehicleID;
            brand = v.brand;
            model = v.model;
            year = v.year;
            price = v.price;
            mileage = v.mileage;
            approved = v.approved;
            totalVehicles++;
        }

        void approve() { approved = true; }
        void removeApproval() { approved = false; }
        void updatePrice(double p) { price = p; }
        void display() const {
            if (approved) {
                cout << "[" << vehicleID << "] " << brand << " " << model << " - PKR " << (long long)price << endl;
            }
        }
        string getBrand() const { return brand; }
        static int getTotalVehicles() { return totalVehicles; }
};

int Vehicle::totalVehicles = 0;

class Message {
    private:
        string sender, receiver, text, date;
        bool readStatus;
        int priority;

    public:
        Message() : sender(""), receiver(""), text(""), date(""), readStatus(false), priority(1) {}
        void display() const { cout << sender << ": " << text << endl; }
        void markRead() { readStatus = true; }
        void setPriority(int p) { priority = p; }
        void clearText() { text = ""; }
};

class Favorite {
    private:
        int vehicleID, priority;
        string dateAdded, notes, category;
        bool notify;

    public:
        Favorite() : vehicleID(0), priority(0), dateAdded(""), notes(""), category("General"), notify(false) {}
        void display() const { cout << "Favorite Vehicle ID: " << vehicleID << endl; }
        void setNotify(bool n) { notify = n; }
        void updateNote(string s) { notes = s; }
        void changePriority(int p) { priority = p; }
};

class User {
    protected:
        const int userID; 
        string name, email, password, phone, city;
        static int totalUsers;

    public:
        User(int id, string n, string e, string p) : userID(id), name(n), email(e), password(p), phone("N/A"), city("N/A") { totalUsers++; }
        virtual void display() const { cout << "User: " << name << endl; }
        void updatePassword(string p) { password = p; }
        void updateContact(string ph) { phone = ph; }
        void changeCity(string c) { city = c; }
        static int getTotalUsers() { return totalUsers; }
};

int User::totalUsers = 0;

class Buyer : public User {
    private:
        Favorite favorites[10]; 
        int favCount, messageCount;
        Message inbox[20];      
        double budget;
        const int maxFavorites; 

    public:
        Buyer(int id, string n, string e, string p) : User(id, n, e, p), favCount(0), messageCount(0), budget(0), maxFavorites(10) {}
        void addFavorite(Favorite f) { if (favCount < maxFavorites) favorites[favCount++] = f; }
        void receiveMessage(Message m) { if (messageCount < 20) inbox[messageCount++] = m; }
        void showFavorites() const { for (int i = 0; i < favCount; i++) favorites[i].display(); }
        void setBudget(double b) { budget = b; }
};

class Seller : public User {
    private:
        double rating;
        int totalSales, experienceYears;
        string showroomName, contactNumber;
        const string sellerBadge; 

    public:
        Seller(int id, string n, string e, string p) : User(id, n, e, p), rating(0.0), totalSales(0), experienceYears(0), sellerBadge("Verified") {}
        void postAd() { cout << "Ad posted.\n"; }
        void updateRating(double r) { rating = r; }
        void markSold() { totalSales++; }
        void setShowroom(string s) { showroomName = s; }
};

class Admin : public User {
    private:
        int approvedCount, removedCount, accessLevel;
        bool superAdmin;
        const string role; 

    public:
        Admin(int id, string n, string e, string p) : User(id, n, e, p), approvedCount(0), removedCount(0), accessLevel(10), superAdmin(true), role("SuperAdmin") {}
        void approveVehicle(Vehicle &v) { v.approve(); approvedCount++; }
        void rejectVehicle(Vehicle &v) { v.removeApproval(); removedCount++; }
        void generateReport() const { cout << "Approved today: " << approvedCount << endl; }
        void resetSystem() { cout << "Logs cleared.\n"; }
};

class Listing {
    private:
        int listingID, views;
        string postingDate, description;
        bool adStatus;
        double discount;
        Vehicle* listedCar;

    public:
        Listing() : listingID(0), views(0), adStatus(false), discount(0.0), listedCar(nullptr) {}
        void linkVehicle(Vehicle* v) { listedCar = v; }
        void updateStatus(bool s) { adStatus = s; }
        void incrementViews() { views++; }
        void applyDiscount(double d) { discount = d; }
        void displayStats() const { cout << "Views: " << views << endl; }
};

class SearchFilter {
    private:
        string filterBrand, fuelPreference;
        double maxPrice, maxMileage;
        int minYear;

    public:
        SearchFilter() : maxPrice(1000000), maxMileage(50000), minYear(2000) {}
        void setBrand(string b) { filterBrand = b; }
        void setMaxPrice(double p) { maxPrice = p; }
        void setMinYear(int y) { minYear = y; }
        void clearFilters() { filterBrand = ""; maxPrice = 1000000; }
};

class Marketplace {
    private:
        Vehicle vehicles[50]; 
        int vehicleCount;
        const string platformName; 
        string location;
        Vehicle* const featuredVehicle; 

    public:
        Marketplace() : platformName("PakWheels Clone"), vehicleCount(0), featuredVehicle(nullptr) {}
        void addVehicle(Vehicle v) { if (vehicleCount < 50) vehicles[vehicleCount++] = v; }
        void displayAll() const { for (int i = 0; i < vehicleCount; i++) vehicles[i].display(); }
        void searchByBrand(string b) const {
            for (int i = 0; i < vehicleCount; i++)
                if (vehicles[i].getBrand() == b) vehicles[i].display();
        }
        void removeVehicle(int id) { cout << "Vehicle removed.\n"; }
};

int main() {
    Engine e1("V8", 400, "Petrol", 4.0, true);
    Transmission t1("Automatic", 6, true, "AWD", 1.2);

    Vehicle v1(101, "Toyota", "Supra", 2022, 8000000, 10000, e1, t1);
    Admin admin(1, "Ali", "admin@pakwheels.com", "123");
    Marketplace market;

    admin.approveVehicle(v1);

    market.addVehicle(v1);

    cout << "--- Marketplace Listings ---\n";
    market.displayAll();

    return 0;
}
