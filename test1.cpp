#include <iostream>  // For cin and cout
#include <string>    // For string type
#include <cstdlib>   // For rand()
#include <ctime>     // For time() to seed random

using namespace std;  // So we don't have to type std:: everywhere

// Define the Pizza class
class Pizza {
private:  // These are hidden; only class functions can access them directly
    string pizzaName;
    string crustType;
    int spicinessLevel;
    bool isExtraCheesy;

public:  // These are accessible from outside the class
    // Default constructor: Sets initial values
    Pizza() {
        pizzaName = "Unnamed";
        crustType = "Thin";  // Default crust as per problem
        spicinessLevel = 0;  // Numeric to 0
        isExtraCheesy = false;  // Bool to false
    }

    // Parameterized constructor: Takes values and uses setters for validation
    Pizza(string name, string crust, int spicy, bool cheesy) {
        setPizzaName(name);  // Use setter (no validation needed)
        setCrustType(crust);  // Validates crust
        setSpicinessLevel(spicy);  // Validates spiciness
        setIsExtraCheesy(cheesy);  // No validation
    }

    // Getters: Just return the values
    string getPizzaName() {
        return pizzaName;
    }

    string getCrustType() {
        return crustType;
    }

    int getSpicinessLevel() {
        return spicinessLevel;
    }

    bool getIsExtraCheesy() {
        return isExtraCheesy;
    }

    // Setters: Change values with checks
    void setPizzaName(string name) {
        pizzaName = name;  // No validation
    }

    void setCrustType(string crust) {
        // Check if it's one of the allowed options (case-sensitive)
        if (crust == "Thin" || crust == "Thick" || crust == "Stuffed") {
            crustType = crust;
        } else {
            crustType = "Thin";  // Invalid? Set to default
        }
    }

    void setSpicinessLevel(int level) {
        // Check range
        if (level >= 1 && level <= 10) {
            spicinessLevel = level;
        } else {
            spicinessLevel = 5;  // Invalid? Set to medium
        }
    }

    void setIsExtraCheesy(bool cheesy) {
        isExtraCheesy = cheesy;  // No validation
    }
};

// Non-member function to fill the array
void prepareOrders(Pizza menu[], int size) {
    // First 4 pizzas: Get input from user
    for (int i = 0; i < 4; i++) {
        string name, crust;
        int spicy;
        bool cheesy;  // We'll input as int (0/1) and convert to bool

        cout << "Enter details for Pizza " << (i + 1) << ":" << endl;
        cout << "Pizza name: ";
        cin >> name;  // Assume no spaces in name
        cout << "Crust type (Thin, Thick, Stuffed): ";
        cin >> crust;
        cout << "Spiciness level (1-10): ";
        cin >> spicy;
        cout << "Extra cheesy? (1 for yes, 0 for no): ";
        int cheesyInput;
        cin >> cheesyInput;
        cheesy = (cheesyInput == 1);  // Convert 1 to true, else false

        // Use setters to store with validation
        menu[i].setPizzaName(name);
        menu[i].setCrustType(crust);
        menu[i].setSpicinessLevel(spicy)
        menu[i].setIsExtraCheesy(cheesy);
    }

    // Seed random number generator (do this once)
    srand(time(0));

    // Remaining 26 pizzas: Auto-fill
    for (int i = 4; i < size; i++) {
        menu[i].setPizzaName("Mystery Pizza");
        menu[i].setCrustType("Thick");
        // Random spiciness: rand() % 10 gives 0-9, +1 makes 1-10
        int randomSpicy = rand() % 10 + 1;
        menu[i].setSpicinessLevel(randomSpicy);
        // Even index? True; odd? False (indices start at 0)
        bool cheesy = (i % 2 == 0);
        menu[i].setIsExtraCheesy(cheesy);
    }
}

int main() {
    const int SIZE = 30;  // Constant for array size
    Pizza menu[SIZE];  // Array of 30 Pizza objects (defaults initialized)

    // Fill the array
    prepareOrders(menu, SIZE);

    // Display pizzas with spiciness 7 or higher
    cout << "\nPizzas with spiciness level 7 or higher:" << endl;
    for (int i = 0; i < SIZE; i++) {
        if (menu[i].getSpicinessLevel() >= 7) {
            cout << "Pizza Index: " << i << endl;
            cout << "Name: " << menu[i].getPizzaName() << endl;
            cout << "Crust: " << menu[i].getCrustType() << endl;
            cout << "Spiciness: " << menu[i].getSpicinessLevel() << endl;
            cout << "Extra Cheesy: " << (menu[i].getIsExtraCheesy() ? "Yes" : "No") << endl;
            cout << "-------------------" << endl;
        }
    }

    return 0;  // End program successfully
}