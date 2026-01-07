#include <bits/stdc++.h>
using namespace std;

class Wizard {
private:
    string wizardName;
    string familiarType;
    int spellPower;
    int manaPool;

public:
    // Default constructor
    Wizard() {
        wizardName = "Unknown";
        familiarType = "None";
        spellPower = 0;
        manaPool = 0;
    }

    // Parameterized constructor
    Wizard(string name, string familiar, int power, int mana) {
        wizardName = name;
        familiarType = familiar;
        spellPower = power;
        manaPool = mana;
    }

    // Getter functions (to display details)
    string getName() const {
        return wizardName;
    }
    string getFamiliar() const {
        return familiarType;
    }
    int getSpellPower() const {
        return spellPower;
    }
    int getManaPool() const {
        return manaPool;
    }

    // The duel function - returns the winner
    Wizard duel(Wizard opponent) {
        // Calculate arcane potential A for this wizard (caller)
        double A_this = pow(spellPower, 0.8) * (manaPool * 1.0) / (manaPool + opponent.spellPower)
                        + log(spellPower + 1) * sqrt(manaPool);

        // Calculate arcane potential A for opponent
        double A_opponent = pow(opponent.spellPower, 0.8) * (opponent.manaPool * 1.0) / (opponent.manaPool + spellPower)
                            + log(opponent.spellPower + 1) * sqrt(opponent.manaPool);

        // Compare and return the winner
        if (A_this > A_opponent) {
            return *this;        // Return the caller (this wizard wins)
        } else if (A_opponent > A_this) {
            return opponent;     // Return the opponent
        } else {
            return *this;        // If equal, return the caller (as per requirement)
        }
    }
};

int main() {
    // Create 5 wizards with the exact stats from the sample
    Wizard wizards[5];

    wizards[0] = Wizard("Merlin", "Owl", 85, 200);
    wizards[1] = Wizard("Gandalf", "Eagle", 90, 180);
    wizards[2] = Wizard("Dumbledore", "Phoenix", 88, 190);
    wizards[3] = Wizard("Surman", "Raven", 82, 170);
    wizards[4] = Wizard("Morgana", "Cat", 87, 185);

    // Tournament: winner starts as the first wizard
    Wizard winner = wizards[0];

    cout << "=== Tournament ===\n" << endl;

    // Duel against the remaining 4 wizards one by one
    for (int i = 1; i < 5; i++) {
        cout << "Round " << i << ": ";
        cout << winner.getName() << ", Familiar: " << winner.getFamiliar()
             << ", Spell Power: " << winner.getSpellPower()
             << ", Mana: " << winner.getManaPool() << endl;

        cout << "vs ";
        cout << wizards[i].getName() << ", Familiar: " << wizards[i].getFamiliar()
             << ", Spell Power: " << wizards[i].getSpellPower()
             << ", Mana: " << wizards[i].getManaPool() << endl;

        winner = winner.duel(wizards[i]);

        cout << "Winner: " << winner.getName() << ", Familiar: " << winner.getFamiliar()
             << ", Spell Power: " << winner.getSpellPower()
             << ", Mana: " << winner.getManaPool() << endl;

        cout << "----" << endl;
    }

    cout << "=== Ultimate Champion ===\n" << endl;
    cout << "Wizard: " << winner.getName()
         << ", Familiar: " << winner.getFamiliar()
         << ", Spell Power: " << winner.getSpellPower()
         << ", Mana: " << winner.getManaPool() << endl;

    return 0;
}