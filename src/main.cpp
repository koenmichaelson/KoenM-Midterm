#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <thread>
#include <chrono>
#include <iomanip>

using namespace std;

// Need to call this to get reference
class Team;

/*


PET CLASS


*/

class Pet {

private:
    bool isEmptySlot;
    string name;
    int curHP;
    int defaultHP;
    int curDmg;
    int defaultDmg;
    int cost;
    int sellPrice;

public:

    enum specialTrait {
        NONE, ARMOR, SPAWN, SNIPE, BUFF
    };

    specialTrait trait;

    Pet() : isEmptySlot(true), name("NULL"),
        curHP(0), defaultHP(0),
        curDmg(0), defaultDmg(0),
        cost(3), sellPrice(1),
        trait(NONE) {
    }

    Pet(string newName, int hp, int dmg, specialTrait newTrait)
        : isEmptySlot(false), name(newName),
        curHP(hp), defaultHP(hp),
        curDmg(dmg), defaultDmg(dmg),
        cost(3), sellPrice(1),
        trait(newTrait) {
    }

    bool isEmpty() const { return isEmptySlot; }
    bool isAlive() const { return curHP > 0 && !isEmptySlot; }

    int getCurHP() const { return curHP; }
    int getDefaultHP() const { return defaultHP; }
    int getDmg() const { return defaultDmg; }
    int getCost() const { return cost; }
    int getSellPrice() const { return sellPrice; }
    string getName() const { return name; }

    string traitToString() const {
        switch (trait) {
        case ARMOR: return "ARMOR";
        case SPAWN: return "SPAWN";
        case SNIPE: return "SNIPE";
        case BUFF: return "BUFF";
        default: return "NONE";
        }
    }

    void takeDmg(int dmgTaken) {
        curHP -= dmgTaken;
        if (curHP < 0) curHP = 0;
    }

    void setSlotEmpty(bool empty) {
        if (empty) *this = Pet();
        else isEmptySlot = false;
    }

    void feedPet() {
        defaultHP += 1;
        curHP += 1;
        defaultDmg += 1;
    }

    // Trait Events
    void onAttack(Team& enemyTeam);
    void onDamaged(int& dmg);
    void onDeath(Team& friendlyTeam);
};


// Team Class -------------------------------------------------------

class Team {
public:
    Pet Pets[5];
    int battleNumber = 1;

    bool isSlotEmpty(int i) const {
        if (i < 0 || i >= 5) return true;
        return Pets[i].isEmpty();
    }

    int findEmptySlot() const {
        for (int i = 0; i < 5; i++)
            if (Pets[i].isEmpty()) return i;
        return -1;
    }

    void addPet(const Pet& p) {
        int slot = findEmptySlot();
        if (slot != -1) {
            Pets[slot] = p;
            cout << "Added " << p.getName()
                << " to slot " << slot << endl;
        }
    }

    void movePetsForward() {

        int write = 0;

        for (int read = 0; read < 5; read++) {
            if (Pets[read].isAlive()) {
                Pets[write++] = Pets[read];
            }
        }

        for (int i = write; i < 5; i++)
            Pets[i].setSlotEmpty(true);
    }

    int countAlivePets() const {
        int count = 0;
        for (int i = 0; i < 5; i++)
            if (Pets[i].isAlive()) count++;
        return count;
    }

    bool hasAlivePets() const {
        return countAlivePets() > 0;
    }

    int getFrontlinePetIndex() const {
        if (!Pets[0].isEmpty() && Pets[0].isAlive())
            return 0;
        return -1;
    }
};


// Trait Functions

void Pet::onDamaged(int& dmg) {

    if (trait == ARMOR) {
        dmg = max(0, dmg - 1);
        cout << name << " blocks damage with ARMOR!\n";
    }
}

void Pet::onAttack(Team& enemyTeam) {

    if (trait == SNIPE) {

        for (int i = 0; i < 5; i++) {

            if (!enemyTeam.isSlotEmpty(i)) {

                enemyTeam.Pets[i].takeDmg(1);

                cout << name
                    << " SNIPES "
                    << enemyTeam.Pets[i].getName()
                    << "!\n";

                break;
            }
        }
    }
}

void Pet::onDeath(Team& friendlyTeam) {

    if (trait == SPAWN) {

        int slot = friendlyTeam.findEmptySlot();

        if (slot != -1) {

            friendlyTeam.Pets[slot] =
                Pet("Token", 1, 1, NONE);

            cout << name << " SPAWNS a Token!\n";
        }
    }

    if (trait == BUFF) {

        for (int i = 0; i < 5; i++) {

            if (!friendlyTeam.isSlotEmpty(i)) {

                friendlyTeam.Pets[i].takeDmg(-1);

                cout << name
                    << " BUFFS "
                    << friendlyTeam.Pets[i].getName()
                    << "!\n";

                break;
            }
        }
    }
}

// SHop Class ------------------------------------------------------

class Shop {

public:
    Pet shop[3];
    Pet available[5];

    Shop() {

        available[0] = Pet("Fish", 3, 3, Pet::NONE);
        available[1] = Pet("Turtle", 3, 2, Pet::ARMOR);
        available[2] = Pet("Dolphin", 3, 1, Pet::SNIPE);
        available[3] = Pet("Ant", 2, 2, Pet::BUFF);
        available[4] = Pet("Spider", 2, 1, Pet::SPAWN);

        refresh();
    }

    void refresh() {
        for (int i = 0; i < 3; i++) {
            shop[i].setSlotEmpty(false);
            shop[i] = available[rand() % 5];
        }
            

    }

    Pet buyPet(int i) const {
        if (i >= 0 && i < 3) return shop[i];
        return Pet();
    }
};


// Operator Overides

ostream& operator<<(ostream& os, const Shop& s) {

    os << "\n--- SHOP ---\n";

    for (int i = 0; i < 3; i++) {
        if (s.shop[i].isEmpty()) {
            os << i + 1 << ". " << "EMPTY\n";
        }
        else {
            os << i + 1 << ": "
                << s.shop[i].getName()
                << " [" << s.shop[i].traitToString() << "] "
                << s.shop[i].getDefaultHP() << "HP "
                << s.shop[i].getDmg() << "DMG\n";
        }
        
    }
    return os;
}

ostream& operator<<(ostream& os, const Team& t) {

    os << "\n--- TEAM ---\n";

    for (int i = 0; i < 5; i++) {

        if (!t.isSlotEmpty(i))
            os << "Slot " << i << ": "
            << t.Pets[i].getName()
            << " [" << t.Pets[i].traitToString() << "] "
            << t.Pets[i].getCurHP() << "HP "
            << t.Pets[i].getDmg() << "Dmg\n";
        else
            os << "Slot " << i << ": EMPTY\n";
    }
    return os;
}

void displayBattlefield(const Team& player,
    const Team& enemy)
{
    cout << "\n";
    cout << "------------------------------------------------------------\n";
    cout << "                    BATTLEFIELD STATUS\n";
    cout << "------------------------------------------------------------\n";
    cout << " SLOT | AI TEAM                    || PLAYER TEAM\n";
    cout << "------------------------------------------------------------\n";

    for (int i = 0; i < 5; i++) {

        cout << "  " << i << "   | ";

        // AI SIDE
        if (!enemy.isSlotEmpty(i)) {

            const Pet& p = enemy.Pets[i];

            cout << setw(8) << left << p.getName()
                << " "
                << "("
                << p.getDmg()
                << "/"
                << p.getCurHP()
                << ")"
                << " [" << p.traitToString() << "]";

        }
        else
            cout << setw(22) << left << "EMPTY";

        cout << " || ";

        // PLAYER SIDE
        if (!player.isSlotEmpty(i)) {

            const Pet& p = player.Pets[i];

            cout << setw(8) << left << p.getName()
                << " "
                << "("
                << p.getDmg()
                << "/"
                << p.getCurHP()
                << ")"
                << " [" << p.traitToString() << "]";
        }
        else
            cout << "EMPTY";

        cout << endl;
    }
    cout << "------------------------------------------------------------\n\n";
}


// Battle -------------------------------------------------------

void battlePhase(Team player, Team enemy)
{
    cout << "\n";
    cout << "------------------------------------------------------------\n";
    cout << "                     BATTLE STARTS\n";
    cout << "------------------------------------------------------------\n";

    int round = 1;

    while (player.hasAlivePets() &&
        enemy.hasAlivePets())
    {
        cout << "\n-------------- ROUND "
            << round
            << " --------------\n";

        displayBattlefield(player, enemy);

        int pIndex = player.getFrontlinePetIndex();
        int eIndex = enemy.getFrontlinePetIndex();

        Pet& playerPet = player.Pets[pIndex];
        Pet& enemyPet = enemy.Pets[eIndex];

        this_thread::sleep_for(chrono::milliseconds(1000));

        // Pre attack traits
        enemyPet.onAttack(player);
        playerPet.onAttack(enemy);

        int playerDamage = playerPet.getDmg();
        int enemyDamage = enemyPet.getDmg();

        //Armor traits
        playerPet.onDamaged(enemyDamage);
        enemyPet.onDamaged(playerDamage);

        cout << "\n>>> ATTACK!\n";

        // Timer
        this_thread::sleep_for(chrono::milliseconds(600));

        playerPet.takeDmg(enemyDamage);
        enemyPet.takeDmg(playerDamage);

        // Adjust deaths if any
        if (!playerPet.isAlive()) {
            cout << playerPet.getName()
                << " has fallen!\n";

            playerPet.onDeath(player);
            player.Pets[0].setSlotEmpty(true);
            player.movePetsForward();
        }

        if (!enemyPet.isAlive()) {
            cout << enemyPet.getName()
                << " has fallen!\n";

            enemyPet.onDeath(enemy);
            enemy.Pets[0].setSlotEmpty(true);
            enemy.movePetsForward();
        }

        this_thread::sleep_for(chrono::milliseconds(1000));

        round++;
    }

    cout << "\n----------------------------------------------------------\n";

    if (player.hasAlivePets())
        cout << "PLAYER VICTORY!\n";
    else
        cout << "AI WINS THE BATTLE!\n";

    cout << "----------------------------------------------------------\n";
}


// Main ---------------------------------------------

int main() {

    srand(time(0));

    Shop shop;
    Team player;

    int gold = 10;

    while (true) {

        cout << shop << player;
        cout << "\nGold: " << gold << "\n\n";
        cout << "(1) Buy\n(2) Reroll\n(3) Fight\n(4) Feed Pet\n";

        int choice;
        cin >> choice;

        if (choice == 1) {

            int index;
            cout << "Which Pet would you like to Purchase?\n";
            cin >> index;
            index--;

            Pet p = shop.buyPet(index);
            if (index >= 0 && index < 3) {
                if (!shop.shop[index].isEmpty()) {
                    if (gold >= p.getCost()) {
                        player.addPet(p);
                        gold -= p.getCost();

                        shop.shop[index].setSlotEmpty(true);
                    }
                }
                else {
                    cout << "Invalid Option\n";
                }
                
            }
            else {
                cout << "Invalid Option\n";
            }
            
        }
        else if (choice == 2) {
            shop.refresh();
            gold--;
        }
        else if (choice == 3) {

            Team ai;

            for (int i = 0; i < 5; i++)
                ai.addPet(shop.available[rand() % 5]);

            battlePhase(player, ai);

            gold = 10;
        }
        else if (choice == 4) {

            int index;
            cout << "Which Pet would you like to Feed?\n";
            cin >> index;

            if (player.isSlotEmpty(index) || index < 0 && index > 4) {

                cout << "No Pets in Selected Slot!";
            }else{

                // it's giving me sqiggle but it works...
                player.Pets[index].feedPet();

                gold -= 3;

                cout << "Pet Fed";
            }
            
            

        }
        else {
            break;
        }
    }
}