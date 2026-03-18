#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <cctype>

using namespace std;

// Configuration class for managing costs and settings
class Config {
public:
    // Material costs per unit
    static const double CEMENT_COST;
    static const double BRICKS_COST;
    static const double PAINT_COST;
    static const double STEEL_COST;
    static const double WOOD_COST;
    static const double TILES_COST;
    
    // Labor rates per square meter
    static const double HOUSE_LABOR_RATE;
    static const double BUILDING_LABOR_RATE;
    
    // Quality multipliers
    static const double BASIC_MULTIPLIER;
    static const double STANDARD_MULTIPLIER;
    static const double PREMIUM_MULTIPLIER;
    
    // Location multipliers
    static double getLocationMultiplier(const string& location) {
        if (location == "Urban") return 1.2;
        if (location == "Suburban") return 1.0;
        if (location == "Rural") return 0.9;
        return 1.0;
    }
};

// Initialize static members
const double Config::CEMENT_COST = 12.0;
const double Config::BRICKS_COST = 0.6;
const double Config::PAINT_COST = 6.0;
const double Config::STEEL_COST = 8.0;
const double Config::WOOD_COST = 15.0;
const double Config::TILES_COST = 25.0;
const double Config::HOUSE_LABOR_RATE = 12.0;
const double Config::BUILDING_LABOR_RATE = 18.0;
const double Config::BASIC_MULTIPLIER = 1.0;
const double Config::STANDARD_MULTIPLIER = 1.3;
const double Config::PREMIUM_MULTIPLIER = 1.8;

// Quality enum for better type safety
enum Quality { BASIC = 0, STANDARD = 1, PREMIUM = 2 };

// Enhanced input validation class
class InputValidator {
public:
    template <typename T>
    static T getValidInput(const string& prompt, T minVal = -999999, T maxVal = 999999) {
        T value;
        while (true) {
            cout << prompt;
            if (cin >> value && value >= minVal && value <= maxVal) {
                return value;
            }
            cout << "Invalid input. Please enter a value between " << minVal << " and " << maxVal << "." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    
    static string getValidStringInput(const string& prompt, bool alphabeticOnly = true) {
        string value;
        while (true) {
            cout << prompt;
            cin >> value;
            
            if (alphabeticOnly) {
                bool valid = true;
                for (int i = 0; i < value.length(); ++i) {
                    if (!isalpha(value[i])) {
                        valid = false;
                        break;
                    }
                }
                if (!valid) {
                    cout << "Please enter alphabetic characters only." << endl;
                    continue;
                }
            }
            return value;
        }
    }
    
    static string getValidChoice(const string& prompt, const vector<string>& options) {
        string choice;
        while (true) {
            cout << prompt << " (";
            for (int i = 0; i < options.size(); ++i) {
                cout << options[i];
                if (i < options.size() - 1) cout << ", ";
            }
            cout << "): ";
            cin >> choice;
            
            for (int i = 0; i < options.size(); ++i) {
                if (options[i] == choice) {
                    return choice;
                }
            }
            cout << "Invalid choice. Please select from the given options." << endl;
        }
    }
};

// Material structure
struct Material {
    string name;
    double costPerUnit;
    string unit;
    
    Material(const string& n, double cost, const string& u) 
        : name(n), costPerUnit(cost), unit(u) {}
    
    double calculateCost(double quantity) const {
        return quantity * costPerUnit;
    }
};

// Enhanced Warehouse class
class Warehouse {
private:
    vector<Material> materials;
    
public:
    Warehouse() {
        materials.push_back(Material("Cement", Config::CEMENT_COST, "bags"));
        materials.push_back(Material("Bricks", Config::BRICKS_COST, "pieces"));
        materials.push_back(Material("Paint", Config::PAINT_COST, "liters"));
        materials.push_back(Material("Steel", Config::STEEL_COST, "kg"));
        materials.push_back(Material("Wood", Config::WOOD_COST, "cubic meters"));
        materials.push_back(Material("Tiles", Config::TILES_COST, "square meters"));
    }
    
    struct MaterialEstimate {
        string name;
        double quantity;
        double cost;
        string unit;
    };
    
    vector<MaterialEstimate> estimateMaterials(double area, Quality quality) const {
        vector<MaterialEstimate> estimates;
        double qualityMultiplier = getQualityMultiplier(quality);
        
        // Enhanced material calculations
        double quantities[] = {
            area * 0.12 * qualityMultiplier,  // cement
            area * 2.5 * qualityMultiplier,   // bricks
            area * 0.08 * qualityMultiplier,  // paint
            area * 0.15 * qualityMultiplier,  // steel
            area * 0.05 * qualityMultiplier,  // wood
            area * 0.3 * qualityMultiplier    // tiles
        };
        
        for (int i = 0; i < materials.size(); ++i) {
            MaterialEstimate est;
            est.name = materials[i].name;
            est.quantity = quantities[i];
            est.cost = materials[i].calculateCost(quantities[i]);
            est.unit = materials[i].unit;
            estimates.push_back(est);
        }
        
        return estimates;
    }
    
    void displayMaterialEstimates(const vector<MaterialEstimate>& estimates) const {
        cout << "\n=== MATERIAL ESTIMATES ===" << endl;
        double totalCost = 0;
        for (int i = 0; i < estimates.size(); ++i) {
            cout << estimates[i].name << ": " << estimates[i].quantity 
                 << " " << estimates[i].unit << " ($" << estimates[i].cost << ")" << endl;
            totalCost += estimates[i].cost;
        }
        cout << "Total Material Cost: $" << totalCost << endl;
    }
    
private:
    double getQualityMultiplier(Quality quality) const {
        switch (quality) {
            case BASIC: return Config::BASIC_MULTIPLIER;
            case STANDARD: return Config::STANDARD_MULTIPLIER;
            case PREMIUM: return Config::PREMIUM_MULTIPLIER;
            default: return Config::STANDARD_MULTIPLIER;
        }
    }
};

// Project Timeline class
class ProjectTimeline {
private:
    struct Phase {
        string name;
        int days;
        Phase(const string& n, int d) : name(n), days(d) {}
    };
    vector<Phase> phases;
    
public:
    ProjectTimeline(double area, const string& constructionType) {
        calculateTimeline(area, constructionType);
    }
    
    void calculateTimeline(double area, const string& constructionType) {
        double baseTime = (constructionType == "House") ? area * 0.6 : area * 0.9;
        
        phases.push_back(Phase("Planning & Permits", (int)(baseTime * 0.15)));
        phases.push_back(Phase("Foundation", (int)(baseTime * 0.20)));
        phases.push_back(Phase("Framing", (int)(baseTime * 0.25)));
        phases.push_back(Phase("Roofing", (int)(baseTime * 0.15)));
        phases.push_back(Phase("Electrical & Plumbing", (int)(baseTime * 0.15)));
        phases.push_back(Phase("Finishing", (int)(baseTime * 0.10)));
    }
    
    void displayTimeline() const {
        cout << "\n=== PROJECT TIMELINE ===" << endl;
        int totalDays = 0;
        for (int i = 0; i < phases.size(); ++i) {
            cout << phases[i].name << ": " << phases[i].days << " days" << endl;
            totalDays += phases[i].days;
        }
        cout << "Total Estimated Time: " << totalDays << " days" << endl;
    }
    
    int getTotalDays() const {
        int total = 0;
        for (int i = 0; i < phases.size(); ++i) {
            total += phases[i].days;
        }
        return total;
    }
};

// Enhanced Room base class
class Room {
protected:
    string type;
    double area;
    int windows;
    int doors;
    Quality quality;
    
public:
    Room(const string& type, double area, int windows, int doors, Quality quality = STANDARD)
        : type(type), area(area), windows(windows), doors(doors), quality(quality) {
        if (area <= 0 || windows < 0 || doors < 0) {
            cout << "Warning: Invalid room parameters corrected." << endl;
            if (area <= 0) this->area = 10;
            if (windows < 0) this->windows = 0;
            if (doors < 0) this->doors = 0;
        }
    }
    
    virtual ~Room() {}
    virtual double calculateCost() const = 0;
    virtual double calculateMaterialCost() const = 0;
    
    void displayInfo() const {
        cout << "Type: " << type << "\nArea: " << area << " sq. m"
             << "\nWindows: " << windows << "\nDoors: " << doors
             << "\nQuality: " << getQualityString() << endl;
    }
    
    // Getters
    double getArea() const { return area; }
    int getWindows() const { return windows; }
    int getDoors() const { return doors; }
    string getType() const { return type; }
    Quality getQuality() const { return quality; }
    
protected:
    string getQualityString() const {
        switch (quality) {
            case BASIC: return "Basic";
            case STANDARD: return "Standard";
            case PREMIUM: return "Premium";
            default: return "Standard";
        }
    }
    
    double getQualityMultiplier() const {
        switch (quality) {
            case BASIC: return Config::BASIC_MULTIPLIER;
            case STANDARD: return Config::STANDARD_MULTIPLIER;
            case PREMIUM: return Config::PREMIUM_MULTIPLIER;
            default: return Config::STANDARD_MULTIPLIER;
        }
    }
};

// Enhanced derived room classes
class LivingRoom : public Room {
public:
    LivingRoom(double area, int windows, int doors, Quality quality = STANDARD)
        : Room("Living Room", area, windows, doors, quality) {}
    
    double calculateCost() const {
        return (area * 80 + windows * 250 + doors * 180) * getQualityMultiplier();
    }
    
    double calculateMaterialCost() const {
        return area * 45 * getQualityMultiplier();
    }
};

class Kitchen : public Room {
public:
    Kitchen(double area, int windows, int doors, Quality quality = STANDARD)
        : Room("Kitchen", area, windows, doors, quality) {}
    
    double calculateCost() const {
        return (area * 120 + windows * 300 + doors * 200) * getQualityMultiplier();
    }
    
    double calculateMaterialCost() const {
        return area * 75 * getQualityMultiplier();
    }
};

class GuestRoom : public Room {
public:
    GuestRoom(double area, int windows, int doors, Quality quality = STANDARD)
        : Room("Guest Room", area, windows, doors, quality) {}
    
    double calculateCost() const {
        return (area * 70 + windows * 220 + doors * 160) * getQualityMultiplier();
    }
    
    double calculateMaterialCost() const {
        return area * 40 * getQualityMultiplier();
    }
};

class Bathroom : public Room {
public:
    Bathroom(double area, int windows, int doors, Quality quality = STANDARD)
        : Room("Bathroom", area, windows, doors, quality) {}
    
    double calculateCost() const {
        return (area * 150 + windows * 350 + doors * 220) * getQualityMultiplier();
    }
    
    double calculateMaterialCost() const {
        return area * 90 * getQualityMultiplier();
    }
};

class Bedroom : public Room {
public:
    Bedroom(double area, int windows, int doors, Quality quality = STANDARD)
        : Room("Bedroom", area, windows, doors, quality) {}
    
    double calculateCost() const {
        return (area * 75 + windows * 240 + doors * 170) * getQualityMultiplier();
    }
    
    double calculateMaterialCost() const {
        return area * 42 * getQualityMultiplier();
    }
};

class Office : public Room {
public:
    Office(double area, int windows, int doors, Quality quality = STANDARD)
        : Room("Office", area, windows, doors, quality) {}
    
    double calculateCost() const {
        return (area * 85 + windows * 260 + doors * 180) * getQualityMultiplier();
    }
    
    double calculateMaterialCost() const {
        return area * 50 * getQualityMultiplier();
    }
};

// Enhanced Construction base class
class Construction {
protected:
    string type;
    double area;
    vector<Room*> rooms;  // Using raw pointers instead of unique_ptr
    Quality quality;
    string location;
    ProjectTimeline* timeline;  // Using raw pointer instead of unique_ptr
    
public:
    Construction(const string& type, double area, Quality quality, const string& location)
        : type(type), area(area), quality(quality), location(location) {
        timeline = new ProjectTimeline(area, type);
    }
    
    virtual ~Construction() {
        // Clean up memory
        for (int i = 0; i < rooms.size(); ++i) {
            delete rooms[i];
        }
        delete timeline;
    }
    
    virtual double calculateLabor() const = 0;
    virtual double calculateBaseCost() const = 0;
    
    void addRoom(Room* room) {
        double totalRoomArea = getTotalRoomArea();
        if (totalRoomArea + room->getArea() > area * 0.9) {
            cout << "Warning: Room area exceeds 90% of construction area. Room added but may cause issues." << endl;
        }
        rooms.push_back(room);
    }
    
    virtual void displayInfo() const {
        cout << "\n=== CONSTRUCTION DETAILS ===" << endl;
        cout << "Type: " << type << "\nTotal Area: " << area << " sq. m"
             << "\nQuality Level: " << getQualityString()
             << "\nLocation: " << location
             << "\nNumber of Rooms: " << rooms.size() << endl;
        
        cout << "\n--- ROOM DETAILS ---" << endl;
        for (int i = 0; i < rooms.size(); ++i) {
            rooms[i]->displayInfo();
            cout << "Room Cost: $" << rooms[i]->calculateCost() << "\n" << endl;
        }
        
        displayCostBreakdown();
        timeline->displayTimeline();
    }
    
    double getTotalRoomCost() const {
        double total = 0;
        for (int i = 0; i < rooms.size(); ++i) {
            total += rooms[i]->calculateCost();
        }
        return total;
    }
    
    double getTotalRoomArea() const {
        double total = 0;
        for (int i = 0; i < rooms.size(); ++i) {
            total += rooms[i]->getArea();
        }
        return total;
    }
    
    double getArea() const { return area; }
    Quality getQuality() const { return quality; }
    string getLocation() const { return location; }
    
protected:
    string getQualityString() const {
        switch (quality) {
            case BASIC: return "Basic";
            case STANDARD: return "Standard";
            case PREMIUM: return "Premium";
            default: return "Standard";
        }
    }
    
    double getQualityMultiplier() const {
        switch (quality) {
            case BASIC: return Config::BASIC_MULTIPLIER;
            case STANDARD: return Config::STANDARD_MULTIPLIER;
            case PREMIUM: return Config::PREMIUM_MULTIPLIER;
            default: return Config::STANDARD_MULTIPLIER;
        }
    }
    
    void displayCostBreakdown() const {
        cout << "\n=== COST BREAKDOWN ===" << endl;
        double roomCost = getTotalRoomCost();
        double laborCost = calculateLabor();
        double baseCost = calculateBaseCost();
        double locationMultiplier = Config::getLocationMultiplier(location);
        double totalCost = (roomCost + laborCost + baseCost) * locationMultiplier;
        
        cout << "Room Costs: $" << roomCost << endl;
        cout << "Labor Costs: $" << laborCost << endl;
        cout << "Base Construction: $" << baseCost << endl;
        cout << "Location Multiplier: " << locationMultiplier << "x" << endl;
        cout << "TOTAL ESTIMATED COST: $" << totalCost << endl;
    }
};

// Enhanced House class
class House : public Construction {
private:
    string colorScheme;
    int numFloors;
    int garageSize;
    bool hasBalcony;
    bool hasGarden;
    
public:
    House(const string& type, double area, Quality quality, const string& location)
        : Construction(type, area, quality, location), numFloors(1), garageSize(0), hasBalcony(false), hasGarden(false) {
        
        colorScheme = InputValidator::getValidStringInput("Enter house color scheme: ");
        numFloors = InputValidator::getValidInput<int>("Enter number of floors (1-3): ", 1, 3);
        garageSize = InputValidator::getValidInput<int>("Enter garage size (cars, 0-4): ", 0, 4);
        
        cout << "Does the house have a balcony? (1 for Yes, 0 for No): ";
        hasBalcony = InputValidator::getValidInput<int>("", 0, 1) == 1;
        
        cout << "Does the house have a garden? (1 for Yes, 0 for No): ";
        hasGarden = InputValidator::getValidInput<int>("", 0, 1) == 1;
    }
    
    double calculateLabor() const {
        double baseLabor = area * Config::HOUSE_LABOR_RATE;
        double floorMultiplier = 1.0 + (numFloors - 1) * 0.2;
        return baseLabor * floorMultiplier * getQualityMultiplier();
    }
    
    double calculateBaseCost() const {
        double baseCost = area * 150;
        baseCost += garageSize * 5000;
        if (hasBalcony) baseCost += 3000;
        if (hasGarden) baseCost += 2000;
        return baseCost * getQualityMultiplier();
    }
    
    void displayInfo() const {
        Construction::displayInfo();
        cout << "\n--- HOUSE FEATURES ---" << endl;
        cout << "Color Scheme: " << colorScheme << endl;
        cout << "Number of Floors: " << numFloors << endl;
        cout << "Garage Size: " << garageSize << " cars" << endl;
        cout << "Has Balcony: " << (hasBalcony ? "Yes" : "No") << endl;
        cout << "Has Garden: " << (hasGarden ? "Yes" : "No") << endl;
    }
};

// Enhanced Building class
class Building : public Construction {
private:
    int numFloors;
    string colorScheme;
    bool hasElevator;
    bool hasParking;
    
public:
    Building(const string& type, double area, Quality quality, const string& location)
        : Construction(type, area, quality, location), hasElevator(false), hasParking(false) {
        
        numFloors = InputValidator::getValidInput<int>("Enter number of floors (1-10): ", 1, 10);
        colorScheme = InputValidator::getValidStringInput("Enter building color scheme: ");
        
        if (numFloors > 3) {
            cout << "Building has more than 3 floors. Elevator recommended." << endl;
            cout << "Include elevator? (1 for Yes, 0 for No): ";
            hasElevator = InputValidator::getValidInput<int>("", 0, 1) == 1;
        }
        
        cout << "Include parking facility? (1 for Yes, 0 for No): ";
        hasParking = InputValidator::getValidInput<int>("", 0, 1) == 1;
    }
    
    double calculateLabor() const {
        double baseLabor = area * Config::BUILDING_LABOR_RATE;
        double floorMultiplier = 1.0 + (numFloors - 1) * 0.15;
        return baseLabor * floorMultiplier * getQualityMultiplier();
    }
    
    double calculateBaseCost() const {
        double baseCost = area * 250;
        if (hasElevator) baseCost += numFloors * 8000;
        if (hasParking) baseCost += area * 50;
        return baseCost * getQualityMultiplier();
    }
    
    void displayInfo() const {
        Construction::displayInfo();
        cout << "\n--- BUILDING FEATURES ---" << endl;
        cout << "Color Scheme: " << colorScheme << endl;
        cout << "Number of Floors: " << numFloors << endl;
        cout << "Has Elevator: " << (hasElevator ? "Yes" : "No") << endl;
        cout << "Has Parking: " << (hasParking ? "Yes" : "No") << endl;
    }
};

// Room Factory for creating rooms
class RoomFactory {
public:
    static Room* createRoom(const string& roomType, double area, int windows, int doors, Quality quality) {
        if (roomType == "LivingRoom") {
            return new LivingRoom(area, windows, doors, quality);
        } else if (roomType == "Kitchen") {
            return new Kitchen(area, windows, doors, quality);
        } else if (roomType == "GuestRoom") {
            return new GuestRoom(area, windows, doors, quality);
        } else if (roomType == "Bathroom") {
            return new Bathroom(area, windows, doors, quality);
        } else if (roomType == "Bedroom") {
            return new Bedroom(area, windows, doors, quality);
        } else if (roomType == "Office") {
            return new Office(area, windows, doors, quality);
        }
        return NULL;
    }
    
    static vector<string> getAvailableRoomTypes() {
        vector<string> types;
        types.push_back("LivingRoom");
        types.push_back("Kitchen");
        types.push_back("GuestRoom");
        types.push_back("Bathroom");
        types.push_back("Bedroom");
        types.push_back("Office");
        return types;
    }
};

// Menu system
class MenuSystem {
public:
    static void displayWelcome() {
        cout << "===============================================" << endl;
        cout << "    WELCOME TO ENHANCED SMART BUILDERS" << endl;
        cout << "         Professional Construction" << endl;
        cout << "===============================================" << endl;
    }
    
    static void displayMainMenu() {
        cout << "\n=== MAIN MENU ===" << endl;
        cout << "1. Start New Project" << endl;
        cout << "2. View Services" << endl;
        cout << "3. About Us" << endl;
        cout << "4. Exit" << endl;
    }
    
    static Quality getQualityChoice() {
        vector<string> qualityOptions;
        qualityOptions.push_back("Basic");
        qualityOptions.push_back("Standard");
        qualityOptions.push_back("Premium");
        
        string choice = InputValidator::getValidChoice("Select quality level", qualityOptions);
        
        if (choice == "Basic") return BASIC;
        if (choice == "Premium") return PREMIUM;
        return STANDARD;
    }
    
    static string getLocationChoice() {
        vector<string> locationOptions;
        locationOptions.push_back("Urban");
        locationOptions.push_back("Suburban");
        locationOptions.push_back("Rural");
        
        return InputValidator::getValidChoice("Select location type", locationOptions);
    }
    
    static void displayServices() {
        cout << "\n=== OUR SERVICES ===" << endl;
        cout << "• Residential Houses (50-500 sq.m)" << endl;
        cout << "• Commercial Buildings (100-1000 sq.m)" << endl;
        cout << "• Multiple room types: Living Room, Kitchen, Bedroom, Bathroom, Office, Guest Room" << endl;
        cout << "• Three quality levels: Basic, Standard, Premium" << endl;
        cout << "• Location-based pricing" << endl;
        cout << "• Complete material estimation" << endl;
        cout << "• Detailed project timeline" << endl;
        cout << "• Professional cost breakdown" << endl;
    }
    
    static void displayAbout() {
        cout << "\n=== ABOUT ENHANCED SMART BUILDERS ===" << endl;
        cout << "We are a professional construction company with over 10 years of experience." << endl;
        cout << "Our enhanced system provides:" << endl;
        cout << "• Accurate cost estimation" << endl;
        cout << "• Quality material sourcing" << endl;
        cout << "• Professional project management" << endl;
        cout << "• Timely delivery" << endl;
        cout << "• Customer satisfaction guarantee" << endl;
    }
};

class Client {
private:
    string name;
    string contactNumber;
    string email;

public:
    void inputClientDetails() {
        name = InputValidator::getValidStringInput("Enter client name: ", false);
        contactNumber = InputValidator::getValidStringInput("Enter contact number: ", false);
        email = InputValidator::getValidStringInput("Enter email address: ", false);
    }

    void displayClientDetails() const {
        cout << "\n=== CLIENT DETAILS ===" << endl;
        cout << "Name: " << name << endl;
        cout << "Contact: " << contactNumber << endl;
        cout << "Email: " << email << endl;
    }

    string getFormattedDetails() const {
        return "Client Name: " + name + "\nContact: " + contactNumber + "\nEmail: " + email + "\n";
    }
};

void saveProjectToFile(const Construction* project, const Client& client, const vector<Warehouse::MaterialEstimate>& materials) {
    ofstream file("project_data.txt", ios::app);
    if (!file.is_open()) {
        cerr << "Error: Could not open file to save project." << endl;
        return;
    }

    file << "========== PROJECT SUMMARY ==========\n";
    file << client.getFormattedDetails();
    file << "Construction Type: " << project->getType() << "\n";
    file << "Total Area: " << project->getArea() << " sq.m\n";
    file << "Location: " << project->getLocation() << "\n";

    string qualityStr = (project->getQuality() == BASIC) ? "Basic" : (project->getQuality() == PREMIUM) ? "Premium" : "Standard";
    file << "Quality: " << qualityStr << "\n";

    file << "\n--- Material Estimates ---\n";
    double totalMat = 0;
    for (const auto& est : materials) {
        file << est.name << ": " << est.quantity << " " << est.unit << " = $" << est.cost << "\n";
        totalMat += est.cost;
    }
    file << "Total Material Cost: $" << totalMat << "\n";
    file << "======================================\n\n";
    file.close();
    cout << "\nProject saved to 'project_data.txt'\n";
}

// Add this inside Construction class:
string getType() const { return type; }

// === MODIFY INSIDE CASE 1 of MAIN ===
// Insert after quality, location and area inputs:
Client client;
client.inputClientDetails();

// Insert after warehouse material estimates displayed:
saveProjectToFile(construction, client, estimates);

// === Add Simulation Block ===
char simulate;
cout << "\nWould you like to simulate cost with a different configuration? (Y/N): ";
cin >> simulate;

if (simulate == 'Y' || simulate == 'y') {
    Quality newQuality = MenuSystem::getQualityChoice();
    string newLocation = MenuSystem::getLocationChoice();

    double roomCost = construction->getTotalRoomCost();
    double labor = (construction->getArea() * ((construction->getType() == "House") ? Config::HOUSE_LABOR_RATE : Config::BUILDING_LABOR_RATE));
    double baseCost = (construction->getArea() * ((construction->getType() == "House") ? 150 : 250));
    double locationMultiplier = Config::getLocationMultiplier(newLocation);

    double qualityMultiplier = (newQuality == BASIC) ? Config::BASIC_MULTIPLIER :
                               (newQuality == PREMIUM) ? Config::PREMIUM_MULTIPLIER :
                               Config::STANDARD_MULTIPLIER;

    double totalSimulatedCost = (roomCost + (labor * qualityMultiplier) + (baseCost * qualityMultiplier)) * locationMultiplier;

    cout << "\n--- SIMULATED COST ---" << endl;
    cout << "Quality: " << ((newQuality == BASIC) ? "Basic" : (newQuality == PREMIUM ? "Premium" : "Standard")) << endl;
    cout << "Location: " << newLocation << endl;
    cout << "Estimated Cost: $" << totalSimulatedCost << endl;
}
// Main application logic
int main() {
    MenuSystem::displayWelcome();
    
    while (true) {
        MenuSystem::displayMainMenu();
        int choice = InputValidator::getValidInput<int>("Enter your choice (1-4): ", 1, 4);
        
        switch (choice) {
            case 1: {
                // Start new project
                vector<string> constructionTypes;
                constructionTypes.push_back("House");
                constructionTypes.push_back("Building");
                
                string constructionType = InputValidator::getValidChoice("Enter construction type", constructionTypes);
                Quality quality = MenuSystem::getQualityChoice();
                string location = MenuSystem::getLocationChoice();
                
                double area;
                if (constructionType == "House") {
                    area = InputValidator::getValidInput<double>("Enter area (50-500 sq.m): ", 50.0, 500.0);
                } else {
                    area = InputValidator::getValidInput<double>("Enter area (100-1000 sq.m): ", 100.0, 1000.0);
                }
                
                // Create construction object
                Construction* construction;
                if (constructionType == "House") {
                    construction = new House(constructionType, area, quality, location);
                } else {
                    construction = new Building(constructionType, area, quality, location);
                }
                
                // Add rooms
                char addMoreRooms;
                do {
                    vector<string> roomTypes = RoomFactory::getAvailableRoomTypes();
                    string roomType = InputValidator::getValidChoice("Select room type", roomTypes);
                    
                    int roomCount = InputValidator::getValidInput<int>("Enter number of rooms: ", 1, 10);
                    
                    for (int i = 0; i < roomCount; ++i) {
                        cout << "\n--- " << roomType << " " << (i + 1) << " ---" << endl;
                        
                        double roomArea = InputValidator::getValidInput<double>("Room area (sq.m): ", 5.0, 100.0);
                        int windows = InputValidator::getValidInput<int>("Number of windows: ", 0, 10);
                        int doors = InputValidator::getValidInput<int>("Number of doors: ", 1, 5);
                        
                        Room* room = RoomFactory::createRoom(roomType, roomArea, windows, doors, quality);
                        if (room) {
                            construction->addRoom(room);
                        }
                    }
                    
                    cout << "Add another room type? (Y/N): ";
                    cin >> addMoreRooms;
                } while (addMoreRooms == 'Y' || addMoreRooms == 'y');
                
                // Display material estimates
                Warehouse warehouse;
                vector<Warehouse::MaterialEstimate> estimates = warehouse.estimateMaterials(construction->getArea(), quality);
                warehouse.displayMaterialEstimates(estimates);
                
                // Display complete project info
                construction->displayInfo();
                
                // Contract decision
                cout << "\nAre you satisfied with this plan? (Y/N): ";
                char response;
                cin >> response;
                
                if (response == 'Y' || response == 'y') {
                    cout << "\nCongratulations! Contract signed. Construction will begin soon!" << endl;
                    cout << "Thank you for choosing Enhanced Smart Builders!" << endl;
                } else {
                    cout << "Thank you for your interest. Feel free to try another configuration." << endl;
                }
                
                // Clean up memory
                delete construction;
                break;
            }
            case 2:
                MenuSystem::displayServices();
                break;
            case 3:
                MenuSystem::displayAbout();
                break;
            case 4:
                cout << "Thank you for visiting Enhanced Smart Builders. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice." << endl;
        }
        
        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    }
    
    return 0;
}
