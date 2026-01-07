#include <bits/stdc++.h>
using namespace std;

class Wizard {
private:
    string wizardName;
    string familiarType;
    int spellPower;
    int manaPool;

public:
    Wizard() {
        wizardName = "Iruma";
        familiarType = "Pikachu";
        spellPower = 0;
        manaPool = 0;
    }

    Wizard(string name, string type, int power, int mana) {
        wizardName = name;
        familiarType = type;
        spellPower = power;
        manaPool = mana;
    }

    string getwizardname() const {
        return wizardName;
    }

    string getfamiliartype() const {
        return familiarType;
    }

    int getspellPower() const {
        return spellPower;
    }

    int getmanaPool() const {
        return manaPool;
    }

    Wizard duel(Wizard opponent) {
        double score_this = pow(spellPower, 0.8) * (manaPool * 1.0 / (manaPool + opponent.spellPower))
                            + log(spellPower + 1) * sqrt(manaPool);

        double score_opponent = pow(opponent.spellPower, 0.8) * (opponent.manaPool * 1.0 / (opponent.manaPool + spellPower))
                                + log(opponent.spellPower + 1) * sqrt(opponent.manaPool);

        if (score_this > score_opponent) {
            return *this;
        } else if (score_this < score_opponent) {
            return opponent;
        } else {
            return *this;  // tie → current champion wins
        }
    }
};

int main() {
    Wizard wizards[5];
    wizards[0] = Wizard("Merlin", "Owl", 85, 200);
    wizards[1] = Wizard("Gandalf", "Eagle", 90, 180);
    wizards[2] = Wizard("Dumbledore", "Phoenix", 88, 190);
    wizards[3] = Wizard("Surman", "Raven", 82, 170);
    wizards[4] = Wizard("Morgana", "Cat", 87, 185);

    Wizard winner = wizards[0];

    cout << "=== Wizard Tournament Begins ===\n" << endl;

    for (int i = 1; i < 5; i++) {
        cout << "ROUND " << i << ":\n";
        cout << winner.getwizardname() << " (Spell Power: " << winner.getspellPower()
             << ", Mana: " << winner.getmanaPool() << ", Familiar: " << winner.getfamiliartype() << ")\n";

        cout << "    vs\n";

        cout << wizards[i].getwizardname() << " (Spell Power: " << wizards[i].getspellPower()
             << ", Mana: " << wizards[i].getmanaPool() << ", Familiar: " << wizards[i].getfamiliartype() << ")\n\n";

        // ACTUAL DUEL HAPPENS HERE
        winner = winner.duel(wizards[i]);

        cout << "Winner of Round " << i << ": " << winner.getwizardname() << "!\n";
        cout << "----------------------------------------\n\n";
    }

    cout << "=== ULTIMATE CHAMPION ===\n";
    cout << "Wizard: " << winner.getwizardname() << endl;
    cout << "Familiar: " << winner.getfamiliartype() << endl;
    cout << "Spell Power: " << winner.getspellPower() << endl;
    cout << "Mana Pool: " << winner.getmanaPool() << endl;

    return 0;
}