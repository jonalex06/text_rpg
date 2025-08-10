#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

class Character {
protected:
    string name;
    int maxHP;
    int currentHP;
    int attackPower;

public:
    Character(string n, int hp, int attack) : name(n), maxHP(hp), currentHP(hp), attackPower(attack) {}

    virtual ~Character() {}

    string getName() const { return name; }
    int getHP() const { return currentHP; }

    virtual void attack(Character& target) {
        int damage = rand() % attackPower + 1;
        cout << name << " attacks " << target.getName() << " for " << damage << " damage.\n";
        target.takeDamage(damage);
    }

    virtual void takeDamage(int dmg) {
        currentHP -= dmg;
        if (currentHP < 0) currentHP = 0;
    }

    bool isAlive() const {
        return currentHP > 0;
    }

    virtual void specialAction(Character& target) {
        // base characters have no special action
        cout << name << " tries to do a special move, but nothing happens.\n";
    }

    virtual void displayStatus() const {
        cout << name << ": " << currentHP << "/" << maxHP << " HP\n";
    }
};

class Player : public Character {
    int mana;

public:
    Player(string n, int hp, int attack, int m) : Character(n, hp, attack), mana(m) {}

    void specialAction(Character& target) override {
        if (mana >= 5) {
            int damage = attackPower * 2;
            cout << name << " uses a powerful magic attack on " << target.getName() << " for " << damage << " damage!\n";
            target.takeDamage(damage);
            mana -= 5;
        } else {
            cout << name << " tries to use magic but does not have enough mana.\n";
        }
    }

    void regenerateMana() {
        mana += 2;
        if (mana > 10) mana = 10;
    }

    void displayStatus() const override {
        cout << name << ": " << currentHP << "/" << maxHP << " HP, Mana: " << mana << "/10\n";
    }
};

class Enemy : public Character {
public:
    Enemy(string n, int hp, int attack) : Character(n, hp, attack) {}

    void attack(Character& target) override {
        // Enemy has a chance to do a critical hit
        int critChance = rand() % 100;
        int damage = rand() % attackPower + 1;
        if (critChance < 20) {
            damage *= 2;
            cout << name << " lands a CRITICAL HIT!\n";
        }
        cout << name << " attacks " << target.getName() << " for " << damage << " damage.\n";
        target.takeDamage(damage);
    }
};

void battle(Player& player, Enemy& enemy) {
    cout << "Battle Start: " << player.getName() << " vs. " << enemy.getName() << "\n";

    while (player.isAlive() && enemy.isAlive()) {
        player.displayStatus();
        enemy.displayStatus();

        cout << "\nChoose your action:\n1. Attack\n2. Special Attack (Costs 5 Mana)\nChoice: ";
        int choice;
        cin >> choice;

        if (choice == 1) {
            player.attack(enemy);
        } else if (choice == 2) {
            player.specialAction(enemy);
        } else {
            cout << "Invalid choice. You lose your turn.\n";
        }

        if (!enemy.isAlive()) {
            cout << enemy.getName() << " has been defeated!\n";
            break;
        }

        enemy.attack(player);
        player.regenerateMana();

        if (!player.isAlive()) {
            cout << player.getName() << " has been defeated! Game Over.\n";
            break;
        }
    }
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    cout << "=== Text-Based RPG ===\n";
    cout << "Enter your player name: ";
    string playerName;
    getline(cin, playerName);

    Player player(playerName, 100, 20, 10);
    Enemy enemy("Goblin", 80, 15);

    battle(player, enemy);

    cout << "Thanks for playing!\n";
    return 0;
}
