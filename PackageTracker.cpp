#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>
#include <limits> // Required for numeric_limits

using namespace std;

// Define the maximum size for the in-memory array
const int MAX_PACKAGES = 100; // [cite: 26]
const string DATA_FILE = "packages.txt";

// --- TEMPLATED PACKAGE STRUCT (T1 = ID Type, T2 = Fee Type) ---
template <typename T1, typename T2>
struct Package {
    T1 id;         // T1 is ID type (string or int) [cite: 24]
    string name;   // Recipient name [cite: 19]
    string type;   // Delivery type (Standard/Express/Fragile) [cite: 20]
    int etaHours;  // Delivery ETA (in hours) [cite: 21]
    T2 fee;        // T2 is fee type (float or double) [cite: 25]
    string status; // "Pending" or "Delivered" [cite: 83]
};

// --- FUNCTION DECLARATIONS ---
// Note: Function definitions must accompany the declarations in the same file when using templates.

/**
 * Loads package data from packages.txt into the in-memory array.
 * @return The number of packages loaded.
 */
template <typename T1, typename T2>
int loadPackages(Package<T1, T2> packages[]);

/**
 * Writes all package data from memory to packages.txt.
 */
template <typename T1, typename T2>
void savePackages(Package<T1, T2> packages[], int count);

/**
 * Prompts user for package details and adds a new package to memory.
 */
template <typename T1, typename T2>
void addPackage(Package<T1, T2> packages[], int& count);

/**
 * Displays all packages currently in memory (or from the file, depending on interpretation.
 * The requirement says 'Read from packages.txt'[cite: 36], but usually data is managed in memory
 * after load. We will use the in-memory array for consistency with the main loop structure).
 */
template <typename T1, typename T2>
void displayPackages(Package<T1, T2> packages[], int count);

/**
 * Updates the status of a package to "Delivered" in memory.
 */
template <typename T1, typename T2>
void markDelivered(Package<T1, T2> packages[], int count);

/**
 * Calculates and prints the delivery statistics and total revenue.
 */
template <typename T1, typename T2>
void deliveryReport(Package<T1, T2> packages[], int count);


// --- MAIN FUNCTION ---
int main() {
    // Instantiate the array using the types specified in the starter code [cite: 101]
    Package<int, double> packages[MAX_PACKAGES];
    int count = loadPackages(packages); // Load existing data [cite: 102]
    int choice;

    do {
        // Menu Display [cite: 104, 105, 106]
        cout << "\n******** Welcome to Package Delivery Tracker ********\n";
        cout << "Please choose one of the following operations:\n"; // [cite: 9]
        cout << "1. Add New Package\n";       // [cite: 10]
        cout << "2. Display All Packages\n";  // [cite: 11]
        cout << "3. Mark Package as Delivered\n"; // [cite: 12]
        cout << "4. View Delivery Report\n";  // [cite: 13]
        cout << "5. Exit\n";                  // [cite: 14]
        cout << "--> ";

        if (!(cin >> choice)) {
            // Handle non-integer input
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0; // Set to default case
        }

        // Switch statement for menu selection [cite: 108]
        switch (choice) {
        case 1:
            addPackage(packages, count);
            break; // [cite: 110]
        case 2:
            displayPackages(packages, count);
            break; // [cite: 111]
        case 3:
            markDelivered(packages, count);
            break; // [cite: 112]
        case 4:
            deliveryReport(packages, count);
            break; // [cite: 113]
        case 5:
            savePackages(packages, count); // Write data to file [cite: 65, 114]
            cout << "Data saved to " << DATA_FILE << ". Goodbye!" << endl; // [cite: 66, 115]
            break;
        default:
            cout << "Invalid option. Try again.\n"; // [cite: 116]
        }
    } while (choice != 5); // Loop until exit [cite: 117]

    return 0; // [cite: 118]
}

// --- FUNCTION DEFINITIONS ---

template <typename T1, typename T2>
int loadPackages(Package<T1, T2> packages[]) {
    ifstream file(DATA_FILE);
    string line;
    int count = 0;

    // Skip the header line if the file is successfully opened
    if (file.is_open() && getline(file, line)) {
        // Check if the file is empty after the header (optional)
    }

    // Read data lines
    while (getline(file, line) && count < MAX_PACKAGES) {
        stringstream ss(line);
        string segment;

        // Use a temporary string variable for T1 (ID)
        string id_str;

        // 1. ID (T1)
        if (!getline(ss, segment, ',')) continue;
        if constexpr (is_same_v<T1, int>) {
            try {
                packages[count].id = stoi(segment);
            }
            catch (...) {
                continue; // Skip line if conversion fails
            }
        }
        else { // Assume T1 is string
            packages[count].id = segment;
        }

        // 2. Name
        if (!getline(ss, packages[count].name, ',')) continue;

        // 3. Type
        if (!getline(ss, packages[count].type, ',')) continue;

        // 4. ETA Hours (int)
        if (!getline(ss, segment, ',')) continue;
        packages[count].etaHours = stoi(segment);

        // 5. Fee (T2)
        if (!getline(ss, segment, ',')) continue;
        if constexpr (is_same_v<T2, double>) {
            packages[count].fee = stod(segment);
        }
        else if constexpr (is_same_v<T2, float>) {
            packages[count].fee = stof(segment);
        }

        // 6. Status
        if (!getline(ss, packages[count].status, ',')) continue;

        count++;
    }

    file.close();
    return count;
}

template <typename T1, typename T2>
void savePackages(Package<T1, T2> packages[], int count) {
    ofstream file(DATA_FILE);

    if (file.is_open()) {
        // Write CSV header [cite: 68]
        file << "ID,Name,Type,ETA,Fee,Status" << endl;

        // Write data for each package [cite: 65]
        for (int i = 0; i < count; ++i) {
            file << packages[i].id << ","
                << packages[i].name << ","
                << packages[i].type << ","
                << packages[i].etaHours << ","
                << fixed << setprecision(2) << packages[i].fee << ","
                << packages[i].status << endl;
        }
        file.close();
    }
    else {
        cout << "Error: Unable to open file " << DATA_FILE << " for saving.\n";
    }
}

template <typename T1, typename T2>
void addPackage(Package<T1, T2> packages[], int& count) {
    if (count >= MAX_PACKAGES) {
        cout << "Error: Maximum package limit reached (" << MAX_PACKAGES << ").\n";
        return;
    }

    cout << "\n--- Add New Package ---\n";

    // Clear buffer for string inputs after menu choice
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // 1. ID
    cout << "Enter package ID: "; // [cite: 18]
    if constexpr (is_same_v<T1, int>) {
        int id_input;
        while (!(cin >> id_input)) {
            cout << "Invalid input. Enter an integer ID: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        packages[count].id = id_input;
    }
    else { // Assume string ID
        string id_input;
        getline(cin, id_input);
        packages[count].id = id_input;
    }

    // Clear buffer again for subsequent getline
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // 2. Name
    cout << "Enter recipient name: "; // [cite: 19]
    getline(cin, packages[count].name);

    // 3. Type
    cout << "Enter delivery type (Standard/Express/Fragile): "; // [cite: 20]
    getline(cin, packages[count].type);

    // 4. ETA
    cout << "Enter delivery ETA (in hours): "; // [cite: 21]
    while (!(cin >> packages[count].etaHours) || packages[count].etaHours < 0) {
        cout << "Invalid input. Enter a positive integer ETA: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // 5. Fee
    cout << "Enter delivery fee: "; // [cite: 22]
    T2 fee_input;
    while (!(cin >> fee_input) || fee_input < 0) {
        cout << "Invalid input. Enter a positive numeric fee: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    packages[count].fee = fee_input;

    // 6. Status (Initial status is Pending)
    packages[count].status = "Pending";

    // Increment count and confirm
    count++;
    cout << "Package added!\n"; // [cite: 34]
}

template <typename T1, typename T2>
void displayPackages(Package<T1, T2> packages[], int count) {
    cout << "\n============ PACKAGES ============\n"; // [cite: 39]
    if (count == 0) {
        cout << "No packages to display.\n";
        return;
    }

    // Output columns [cite: 37, 40]
    cout << left << setw(8) << "ID"
        << setw(20) << "Name"
        << setw(12) << "Type"
        << setw(6) << "ETA"
        << setw(10) << "Fee"
        << "Status\n";

    // Display all packages
    for (int i = 0; i < count; ++i) {
        cout << left << setw(8) << packages[i].id
            << setw(20) << packages[i].name
            << setw(12) << packages[i].type
            << setw(6) << packages[i].etaHours
            << fixed << setprecision(2) << "$" << setw(9) << packages[i].fee // Example: $19.99 [cite: 41]
            << packages[i].status << "\n";
    }
    cout << "================================\n";
}

template <typename T1, typename T2>
void markDelivered(Package<T1, T2> packages[], int count) {
    if (count == 0) {
        cout << "No packages available to mark as delivered.\n";
        return;
    }

    cout << "Enter package ID to mark as delivered: "; // [cite: 45]
    T1 targetId;

    if constexpr (is_same_v<T1, int>) {
        int id_input;
        while (!(cin >> id_input)) {
            cout << "Invalid input. Enter an integer ID: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        targetId = id_input;
    }
    else { // Assume string ID
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear buffer
        string id_input;
        getline(cin, id_input);
        targetId = id_input;
    }

    bool found = false;
    for (int i = 0; i < count; ++i) {
        if (packages[i].id == targetId) {
            if (packages[i].status == "Pending") {
                packages[i].status = "Delivered"; // Update status in memory [cite: 46]
                cout << "Package " << packages[i].id << " marked as Delivered.\n"; // [cite: 48]
            }
            else {
                cout << "Package " << packages[i].id << " is already marked as Delivered.\n";
            }
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Error: Package with ID " << targetId << " not found.\n";
    }
}

template <typename T1, typename T2>
void deliveryReport(Package<T1, T2> packages[], int count) {
    int deliveredCount = 0;
    double totalRevenue = 0.0; // Use double for revenue calculation for precision

    // Read all packages from memory [cite: 50]
    for (int i = 0; i < count; ++i) {
        if (packages[i].status == "Delivered") {
            deliveredCount++; // Count delivered packages [cite: 52]
            // Calculate total revenue from delivered packages [cite: 53]
            totalRevenue += static_cast<double>(packages[i].fee);
        }
    }

    // Output Report [cite: 54]
    cout << "\n========== DELIVERY REPORT ==========\n"; // [cite: 55]
    cout << "Total Packages: " << count << endl; // Count total packages [cite: 51, 56]
    cout << "Delivered: " << deliveredCount << endl; // [cite: 57]
    cout << "Pending: " << (count - deliveredCount) << endl; // [cite: 58]
    cout << "Total Revenue: $" << fixed << setprecision(2) << totalRevenue << endl; // [cite: 59]
    cout << "=====================================\n";
}