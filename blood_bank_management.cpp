#include <iostream>
using namespace std;

void copyText(char destination[], const char source[], int size) {
    int i = 0;
    while (source[i] != '\0' && i < size - 1) {
        destination[i] = source[i];
        i++;
    }
    destination[i] = '\0';
}

bool sameText(const char first[], const char second[]) {
    int i = 0;
    while (first[i] != '\0' && second[i] != '\0') {
        if (first[i] != second[i]) return false;
        i++;
    }
    return first[i] == second[i];
}

int smaller(int a, int b) {
    return (a < b) ? a : b;
}

class StockException {
private:
    char message[180];
public:
    StockException(const char msg[]) { copyText(message, msg, 180); }
    const char* what() const { return message; }
};

class Donor {
private:
    int donorId;
    char name[40];
    int age;
    char bloodGroup[5];
    char contact[20];
    char lastDonationDate[20];
public:
    Donor() {
        donorId = 0; age = 0;
        name[0] = bloodGroup[0] = contact[0] = lastDonationDate[0] = '\0';
    }

    Donor(int id, const char n[], int a, const char group[],
            const char phone[], const char date[]) {
        donorId = id; age = a;
        copyText(name, n, 40);
        copyText(bloodGroup, group, 5);
        copyText(contact, phone, 20);
        copyText(lastDonationDate, date, 20);
    }

    int getId() const { return donorId; }
    const char* getName() const { return name; }
    const char* getBloodGroup() const { return bloodGroup; }
    const char* getLastDonationDate() const { return lastDonationDate; }

    void updateDonationDate(const char date[]) {
        copyText(lastDonationDate, date, 20);
    }

    void display() const {
        cout << donorId << "\t" << name << "\t" << age << "\t"
            << bloodGroup << "\t" << contact << "\t" << lastDonationDate << '\n';
    }
};

class BloodGroupStock {
private:
    char bloodGroup[5];
    int units;
    const int minimumSafeStock;
    static int totalUnits;
public:
    BloodGroupStock() : units(0), minimumSafeStock(2) { bloodGroup[0] = '\0'; }

    BloodGroupStock(const char group[], int initialUnits)
        : units(initialUnits), minimumSafeStock(2) {
        copyText(bloodGroup, group, 5);
        totalUnits += initialUnits;
    }

    const char* getBloodGroup() const { return bloodGroup; }
    int getUnits() const { return units; }
    int getAvailableForIssue() const {
        return (units > minimumSafeStock) ? units - minimumSafeStock : 0;
    }

    void addUnits(int quantity) {
        if (quantity <= 0) throw StockException("Donation units must be greater than zero.");
        units += quantity;
        totalUnits += quantity;
    }

    void issueUnits(int quantity) {
        if (quantity <= 0) throw StockException("Request units must be greater than zero.");
        if (units - quantity < minimumSafeStock)
            throw StockException("Request would reduce stock below the minimum safe level.");
        units -= quantity;
        totalUnits -= quantity;
    }

    void display() const {
        cout << bloodGroup << "\t\t" << units << "\t\t"
            << minimumSafeStock << "\t\t" << getAvailableForIssue() << '\n';
    }

    static int getTotalUnits() { return totalUnits; }
};

int BloodGroupStock::totalUnits = 0;

class BloodRequest {
private:
    char patientName[40];
    char requiredGroup[5];
    int unitsRequired;
public:
    BloodRequest() { patientName[0] = requiredGroup[0] = '\0'; unitsRequired = 0; }
    BloodRequest(const char name[], const char group[], int units) {
        copyText(patientName, name, 40);
        copyText(requiredGroup, group, 5);
        unitsRequired = units;
    }
    void display() const {
        cout << patientName << "\t" << requiredGroup << "\t" << unitsRequired << '\n';
    }
};

class BloodBank {
private:
    static const int MAX_DONORS = 100;
    static const int MAX_RECORDS = 200;
    Donor donors[MAX_DONORS];
    int donorCount;
    BloodGroupStock stocks[8];
    BloodRequest requests[MAX_RECORDS];
    int requestCount;
    char history[MAX_RECORDS][150];
    int historyCount;
    int nextDonorId;

    int findStockIndex(const char group[]) const {
        for (int i = 0; i < 8; i++)
            if (sameText(stocks[i].getBloodGroup(), group)) return i;
        return -1;
    }

    int findDonorIndex(int id) const {
        for (int i = 0; i < donorCount; i++)
            if (donors[i].getId() == id) return i;
        return -1;
    }

    void addHistory(const char record[]) {
        if (historyCount < MAX_RECORDS) {
            copyText(history[historyCount], record, 150);
            historyCount++;
        }
    }

    bool canDonateTo(const char donorGroup[], const char recipientGroup[]) const {
        char donorABO[3], recipientABO[3];
        int i;
        for (i = 0; donorGroup[i] != '+' && donorGroup[i] != '-' && donorGroup[i] != '\0'; i++)
            donorABO[i] = donorGroup[i];
        donorABO[i] = '\0';
        for (i = 0; recipientGroup[i] != '+' && recipientGroup[i] != '-' && recipientGroup[i] != '\0'; i++)
            recipientABO[i] = recipientGroup[i];
        recipientABO[i] = '\0';

        bool aboCompatible = false;
        if (sameText(donorABO, "O")) aboCompatible = true;
        else if (sameText(donorABO, "A"))
            aboCompatible = sameText(recipientABO, "A") || sameText(recipientABO, "AB");
        else if (sameText(donorABO, "B"))
            aboCompatible = sameText(recipientABO, "B") || sameText(recipientABO, "AB");
        else if (sameText(donorABO, "AB")) aboCompatible = sameText(recipientABO, "AB");

        bool donorPositive = donorGroup[0] != '\0' && donorGroup[0] != 'X' &&
                            donorGroup[0] != '\0' && donorGroup[0] != '-';
        int donorLength = 0, recipientLength = 0;
        while (donorGroup[donorLength] != '\0') donorLength++;
        while (recipientGroup[recipientLength] != '\0') recipientLength++;
        donorPositive = donorGroup[donorLength - 1] == '+';
        bool recipientPositive = recipientGroup[recipientLength - 1] == '+';
        bool rhCompatible = (!donorPositive || recipientPositive);
        return aboCompatible && rhCompatible;
    }

    void displayLowStockAlerts() const {
        bool alertFound = false;
        for (int i = 0; i < 8; i++) {
            if (stocks[i].getUnits() < 5) {
                if (!alertFound) {
                    cout << "\n********** LOW STOCK ALERT **********\n";
                    alertFound = true;
                }
                cout << "WARNING: " << stocks[i].getBloodGroup()
                    << " has only " << stocks[i].getUnits()
                    << " unit(s) remaining. Replenishment required.\n";
            }
        }
        if (alertFound)
            cout << "*************************************\n";
    }

public:
    BloodBank() : donorCount(0),
        stocks{BloodGroupStock("A+", 20), BloodGroupStock("A-", 20),
                BloodGroupStock("B+", 20), BloodGroupStock("B-", 20),
                BloodGroupStock("AB+", 20), BloodGroupStock("AB-", 20),
                BloodGroupStock("O+", 20), BloodGroupStock("O-", 20)},
        requestCount(0), historyCount(0), nextDonorId(1001) {}

    void registerDonor(const char name[], int age, const char group[],
                        const char contact[], const char date[]) {
        if (donorCount >= MAX_DONORS) throw StockException("Donor registry is full.");
        if (name[0] == '\0' || contact[0] == '\0')
            throw StockException("Name and contact number cannot be empty.");
        if (age < 18 || age > 65)
            throw StockException("Donor age must be between 18 and 65 years.");
        if (findStockIndex(group) == -1)
            throw StockException("Invalid blood group. Use A+, A-, B+, B-, AB+, AB-, O+ or O-.");

        donors[donorCount] = Donor(nextDonorId, name, age, group, contact, date);
        cout << "Donor registered successfully. Donor ID: " << nextDonorId << '\n';
        char record[150] = "Donor registered: ";
        int p = 18, i = 0;
        while (name[i] != '\0' && p < 120) record[p++] = name[i++];
        record[p] = '\0';
        addHistory(record);
        donorCount++;
        nextDonorId++;
    }

    void recordDonation(int donorId, int quantity, const char date[]) {
        int index = findDonorIndex(donorId);
        if (index == -1) throw StockException("Donor ID not found.");
        if (quantity <= 0) throw StockException("Donation units must be greater than zero.");
        int stockIndex = findStockIndex(donors[index].getBloodGroup());
        stocks[stockIndex].addUnits(quantity);
        donors[index].updateDonationDate(date);
        cout << "Donation recorded successfully.\n";
        char record[150] = "Blood donation recorded for donor ID: ";
        int p = 38;
        int id = donorId;
        char digits[12]; int count = 0;
        do { digits[count++] = char('0' + id % 10); id /= 10; } while (id > 0);
        while (count > 0) record[p++] = digits[--count];
        record[p] = '\0';
        addHistory(record);
        displayLowStockAlerts();
    }

    void processRequest(const char patient[], const char recipientGroup[], int quantity) {
        if (patient[0] == '\0') throw StockException("Patient name cannot be empty.");
        int exactIndex = findStockIndex(recipientGroup);
        if (exactIndex == -1) throw StockException("Invalid recipient blood group.");
        if (quantity <= 0) throw StockException("Request units must be greater than zero.");
        if (requestCount >= MAX_RECORDS) throw StockException("Request history is full.");

        int availableTotal = 0;
        for (int i = 0; i < 8; i++)
            if (i == exactIndex || canDonateTo(stocks[i].getBloodGroup(), recipientGroup))
                availableTotal += stocks[i].getAvailableForIssue();
        if (availableTotal < quantity)
            throw StockException("Insufficient compatible stock above the minimum safety level.");

        int issuePlan[8] = {0, 0, 0, 0, 0, 0, 0, 0};
        int remaining = quantity;
        for (int pass = 0; pass < 8 && remaining > 0; pass++) {
            int index;
            if (pass == 0) index = exactIndex;
            else {
                index = pass - 1;
                if (index >= exactIndex) index++;
            }
            if (index >= 0 && index < 8 &&
                (index == exactIndex || canDonateTo(stocks[index].getBloodGroup(), recipientGroup))) {
                int take = smaller(remaining, stocks[index].getAvailableForIssue());
                issuePlan[index] = take;
                remaining -= take;
            }
        }

        for (int i = 0; i < 8; i++)
            if (issuePlan[i] > 0) stocks[i].issueUnits(issuePlan[i]);

        requests[requestCount] = BloodRequest(patient, recipientGroup, quantity);
        requestCount++;
        cout << "Request fulfilled successfully. Units issued from:\n";
        for (int i = 0; i < 8; i++)
            if (issuePlan[i] > 0)
                cout << stocks[i].getBloodGroup() << ": " << issuePlan[i] << " unit(s)\n";
        addHistory("A blood request was fulfilled successfully.");
        displayLowStockAlerts();
    }

    void displayDonors() const {
        if (donorCount == 0) { cout << "No donor records found.\n"; return; }
        cout << "ID\tName\tAge\tGroup\tContact\tLast Donation Date\n";
        for (int i = 0; i < donorCount; i++) donors[i].display();
    }

    void displayStock() const {
        cout << "Group\tUnits\tSafety\tAvailable to Issue\n";
        for (int i = 0; i < 8; i++) stocks[i].display();
        cout << "\nTotal blood units in bank: " << BloodGroupStock::getTotalUnits() << '\n';
        displayLowStockAlerts();
    }

    void displayReport() const {
        cout << "\n========== BLOOD BANK SUMMARY REPORT ==========\n";
        cout << "Registered donors: " << donorCount << '\n';
        cout << "Total blood units: " << BloodGroupStock::getTotalUnits() << '\n';
        cout << "Blood requests fulfilled: " << requestCount << '\n';
        cout << "Minimum safe stock per group: 2 units\n\n";
        displayStock();
        cout << "================================================\n";
    }

    void displayHistory() const {
        if (historyCount == 0) { cout << "No transactions recorded yet.\n"; return; }
        cout << "\n========== DONATION & REQUEST HISTORY ==========\n";
        for (int i = 0; i < historyCount; i++) cout << i + 1 << ". " << history[i] << '\n';
    }

    void displayRequests() const {
        if (requestCount == 0) { cout << "No blood requests recorded yet.\n"; return; }
        cout << "Patient\tBlood Group\tUnits\n";
        for (int i = 0; i < requestCount; i++) requests[i].display();
    }
};

int main() {
    BloodBank bank;
    int choice;
    char name[40], group[5], contact[20], date[20];
    cout << "Welcome to Blood Bank Donor Registry & Unit Matcher!\n";
    cout << "Demo stock starts with 20 units for each blood group.\n";

    do {
        cout << "\n===============================================\n";
        cout << "          BLOOD BANK MANAGEMENT SYSTEM\n";
        cout << "===============================================\n";
        cout << "1. Register New Donor\n";
        cout << "2. View All Donors\n";
        cout << "3. Record Blood Donation\n";
        cout << "4. Request Blood\n";
        cout << "5. Check Blood Stock\n";
        cout << "6. Generate Blood Bank Report\n";
        cout << "7. View Donation & Request History\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\nInvalid input! Please select a number from the above choices (1-8).\n";
            continue;
        }

        cin.ignore(1000, '\n');

        try {
            if (choice == 1) {
                cout << "Enter donor name (no spaces; use _ if needed): "; cin >> name;
                int age;
                cout << "Enter donor age: "; cin >> age;
                cout << "Enter blood group (A+, A-, B+, B-, AB+, AB-, O+, O-): "; cin >> group;
                cout << "Enter contact number: "; cin >> contact;
                cout << "Enter last donation date (DD-MM-YYYY or None): "; cin >> date;
                bank.registerDonor(name, age, group, contact, date);
            }
            else if (choice == 2) bank.displayDonors();
            else if (choice == 3) {
                int id, units;
                cout << "Enter donor ID: "; cin >> id;
                cout << "Enter units donated: "; cin >> units;
                cout << "Enter donation date (DD-MM-YYYY): "; cin >> date;
                bank.recordDonation(id, units, date);
            }
            else if (choice == 4) {
                int units;
                cout << "Enter patient name (no spaces; use _ if needed): "; cin >> name;
                cout << "Enter required blood group: "; cin >> group;
                cout << "Enter units required: "; cin >> units;
                bank.processRequest(name, group, units);
            }
            else if (choice == 5) bank.displayStock();
            else if (choice == 6) bank.displayReport();
            else if (choice == 7) bank.displayHistory();
            else if (choice == 8) cout << "\nThank you for using the system.\n";
            else cout << "Invalid menu choice. Select 1 to 8.\n";
        }
        catch (StockException error) {
            cout << "\n[PROJECT EXCEPTION] " << error.what() << '\n';
        }
    } while (choice != 8);
    return 0;
}
