#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <thread>
#include <chrono>
#include <iomanip>

using namespace std;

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

    Pet() : isEmptySlot(true), name("NULL"), curHP(0), defaultHP(0),
        curDmg(0), defaultDmg(0), cost(3), sellPrice(1), trait(NONE) {
    }

    Pet(const Pet& other) : isEmptySlot(other.isEmptySlot), name(other.name),
        curHP(other.curHP), defaultHP(other.defaultHP), curDmg(other.curDmg),
        defaultDmg(other.defaultDmg), cost(other.cost), sellPrice(other.sellPrice),
        trait(other.trait) {
    }

    Pet(string newName, int hp, int dmg, specialTrait newTrait) :
        isEmptySlot(false), name(newName), curHP(hp), defaultHP(hp),
        curDmg(dmg), defaultDmg(dmg), cost(3), sellPrice(1), trait(newTrait) {
    }

    bool isEmpty() const { return isEmptySlot; }
    int getCurHP() const { return curHP; }
    int getDefaultHP() const { return defaultHP; }
    int getDmg() const { return defaultDmg; }
    int getCost() const { return cost; }
    int getSellPrice() const { return sellPrice; }
    string getName() const { return name; }
    specialTrait getTrait() const { return trait; }

    void takeDmg(int dmgTaken) {
        curHP -= dmgTaken;
        if (curHP < 0) curHP = 0;
    }

    bool isAlive() const { return curHP > 0 && !isEmptySlot; }

    void setSlotEmpty(bool empty) {
        if (empty) {
            isEmptySlot = true;
            name = "NULL";
            curHP = 0;
            defaultHP = 0;
            curDmg = 0;
            defaultDmg = 0;
            cost = 3;
            sellPrice = 1;
            trait = NONE;
        }
        else {
            isEmptySlot = false;
        }
    }
};

class Team {
public:
    Pet Pets[5];
    bool isPlayer;
    int battleNumber;

    Team() : battleNumber(1), isPlayer(false) {}

    Team(const Team& other) : isPlayer(other.isPlayer), battleNumber(other.battleNumber) {
        for (int i = 0; i < 5; i++) {
            Pets[i] = other.Pets[i];
        }
    }

    bool isSlotEmpty(int slotIndex) const {
        if (slotIndex < 0 || slotIndex >= 5) return true;
        return Pets[slotIndex].isEmpty();
    }

    int findEmptySlot() const {
        for (int index = 0; index < 5; index++) {
            if (Pets[index].isEmpty()) return index;
        }
        return -1;
    }

    void movePetsForward() {
        int writeIndex = 0;
        for (int readIndex = 0; readIndex < 5; readIndex++) {
            if (Pets[readIndex].isAlive()) {
                if (writeIndex != readIndex) {
                    Pets[writeIndex] = Pets[readIndex];
                }
                writeIndex++;
            }
        }
        for (int i = writeIndex; i < 5; i++) {
            Pets[i].setSlotEmpty(true);
        }
    }

    int countAlivePets() const {
        int count = 0;
        for (int i = 0; i < 5; i++) {
            if (Pets[i].isAlive()) count++;
        }
        return count;
    }

    bool hasAlivePets() const { return countAlivePets() > 0; }

    int getFrontlinePetIndex() const {
        if (!isSlotEmpty(0) && Pets[0].isAlive()) return 0;
        return -1;
    }

    void addPet(const Pet& petToAdd) {
        int slot = findEmptySlot();
        if (slot == -1) {
            cout << "Could not add pet. No empty slots!" << endl;
        }
        else {
            Pets[slot] = petToAdd;
            cout << "Pet added to slot " << slot << endl;
        }
    }

    void removePet(int index) {
        if (index >= 0 && index < 5 && !isSlotEmpty(index)) {
            Pets[index].setSlotEmpty(true);
            cout << "Pet removed from slot " << index << endl;
        }
    }

    void generateRandomTeam(const Pet availablePets[5], int battleNum) {
        battleNumber = battleNum;
        for (int i = 0; i < 5; i++) Pets[i].setSlotEmpty(true);

        int numPets = 3;
        if (battleNum >= 3) numPets = 5;
        else if (battleNum == 2) numPets = 4;

        for (int i = 0; i < numPets; i++) {
            int randPet = rand() % 5;
            Pets[i] = availablePets[randPet];
        }
    }
};

class Shop {
public:
    Pet currentShop[3];
    Pet availablePets[5];

    Shop() {
        availablePets[0] = Pet("Fish", 2, 3, Pet::NONE);
        availablePets[1] = Pet("Turtle", 3, 2, Pet::ARMOR);
        availablePets[2] = Pet("Dolphin", 4, 2, Pet::SNIPE);
        availablePets[3] = Pet("Ant", 2, 2, Pet::BUFF);
        availablePets[4] = Pet("Beaver", 3, 2, Pet::NONE);
        refreshShop();
    }

    void refreshShop() {
        for (int i = 0; i < 3; i++) {
            int randomIndex = rand() % 5;
            currentShop[i] = availablePets[randomIndex];
        }
    }

    Pet buyPet(int index) const {
        if (index >= 0 && index < 3) return currentShop[index];
        return Pet();
    }

    const Pet* getAvailablePets() const { return availablePets; }
};

ostream& operator<<(ostream& os, const Shop& shop) {
    os << "\n+------------------------------+" << endl;
    os << "|      PET SHOP OFFER          |" << endl;
    os << "+------------------------------+" << endl;
    for (int i = 0; i < 3; i++) {
        const Pet& pet = shop.currentShop[i];
        os << "| #" << (i + 1) << ": " << pet.getName() << " ";
        os << pet.getDefaultHP() << "HP " << pet.getDmg() << "DMG $" << pet.getCost() << endl;
    }
    os << "+------------------------------+" << endl;
    return os;
}

ostream& operator<<(ostream& os, const Team& team) {
    os << "\n+------------------------------+" << endl;
    os << "|         YOUR TEAM            |" << endl;
    os << "+------------------------------+" << endl;
    for (int i = 0; i < 5; i++) {
        if (!team.isSlotEmpty(i)) {
            const Pet& pet = team.Pets[i];
            os << "| Slot " << i << ": " << pet.getName() << " ";
            os << pet.getDefaultHP() << "HP " << pet.getDmg() << "DMG" << endl;
        }
        else {
            os << "| Slot " << i << ": [EMPTY]" << endl;
        }
    }
    os << "+------------------------------+" << endl;
    return os;
}

void countdownTimer(int seconds, const string& message) {
    cout << message << endl;
    for (int i = seconds; i > 0; i--) {
        cout << "\rATTACK IN: " << setw(2) << i << "s     ";
        cout.flush();
        this_thread::sleep_for(chrono::seconds(1));
    }
    cout << "\rATTACK!          \n" << flush;
}

void displayBattlefield(const Team& playerTeamCopy, const Team& aiTeamCopy) {
    cout << "\nBATTLEFIELD STATUS:" << endl;
    cout << string(60, '-') << endl;
    cout << "SLOT | AI TEAM           | VS | PLAYER TEAM      " << endl;
    cout << string(60, '-') << endl;

    for (int row = 0; row < 5; row++) {
        cout << " " << row << "   | ";
        if (!aiTeamCopy.isSlotEmpty(row)) {
            const Pet& pet = aiTeamCopy.Pets[row];
            
                cout << pet.getName() << " (" << pet.getDmg() << "/" << pet.getCurHP() << ")";
            
            cout << string(15 - pet.getName().length() - 4, ' ');
        }
        else {
            cout << "EMPTY             ";
        }
        cout << " | VS | ";
        if (!playerTeamCopy.isSlotEmpty(row)) {
            const Pet& pet = playerTeamCopy.Pets[row];
            
                cout << pet.getName() << " (" << pet.getDmg() << "/" << pet.getCurHP() << ")";
        }
        else {
            cout << "EMPTY         ";
        }
        cout << endl;
    }
    cout << string(60, '-') << endl << endl;
}

// FIXED: Proper battle logic with correct pet shifting
void battlePhase(Team& playerTeamCopy, Team& aiTeamCopy, int& wins, int& losses) {
    cout << "\n" << string(50, '=') << endl;
    cout << "     BATTLE " << aiTeamCopy.battleNumber << " STARTED" << endl;
    cout << string(50, '=') << endl;

    int round = 1;

    while (playerTeamCopy.hasAlivePets() && aiTeamCopy.hasAlivePets()) {
        cout << "\n--- ROUND " << round << " ---" << endl;
        displayBattlefield(playerTeamCopy, aiTeamCopy);

        int aiFrontIndex = aiTeamCopy.getFrontlinePetIndex();
        int playerFrontIndex = playerTeamCopy.getFrontlinePetIndex();

        if (aiFrontIndex != -1 && playerFrontIndex != -1) {
            cout << "FRONT COMBAT: ";
            cout << aiTeamCopy.Pets[aiFrontIndex].getName() << " vs ";
            cout << playerTeamCopy.Pets[playerFrontIndex].getName() << endl;

            Pet& aiPet = aiTeamCopy.Pets[aiFrontIndex];
            Pet& playerPet = playerTeamCopy.Pets[playerFrontIndex];

            int aiDamage = aiPet.getDmg();
            int playerDamage = playerPet.getDmg();

            countdownTimer(2, "Attacking ");

            // Apply damage
            aiPet.takeDmg(playerDamage);
            playerPet.takeDmg(aiDamage);

            cout << aiPet.getName() << ": " << aiPet.getCurHP() << "/" << aiPet.getDefaultHP() << " HP" << endl;
            cout << playerPet.getName() << ": " << playerPet.getCurHP() << "/" << playerPet.getDefaultHP() << " HP" << endl << endl;

            if (!aiPet.isAlive()) {
                cout << aiPet.getName() << " has been defeated!" << endl;
                aiTeamCopy.Pets[0].setSlotEmpty(true);
                aiTeamCopy.movePetsForward();
            }
            if (!playerPet.isAlive()) {
                cout << playerPet.getName() << " has been defeated!" << endl;
                playerTeamCopy.Pets[0].setSlotEmpty(true);
                playerTeamCopy.movePetsForward();
            }
        }
        else {
            aiTeamCopy.movePetsForward();
            playerTeamCopy.movePetsForward();

            if (aiTeamCopy.getFrontlinePetIndex() == -1 || playerTeamCopy.getFrontlinePetIndex() == -1) {
                cout << "Game Over" << endl;
                break;
            }
        }
        round++;
    }

    // FIXED: Check FINAL state after all shifting
    int playerAlive = playerTeamCopy.countAlivePets();
    int aiAlive = aiTeamCopy.countAlivePets();

    cout << string(50, '=') << endl;
    cout << "       BATTLE " << aiTeamCopy.battleNumber << " RESULT" << endl;
    cout << string(50, '=') << endl;
    cout << "Player surviving pets: " << playerAlive << endl;
    cout << "AI surviving pets:     " << aiAlive << endl;
    cout << string(50, '-') << endl;

    if (playerAlive > 0 && aiAlive == 0) {
        wins++;
        cout << "VICTORY ACHIEVED!" << endl;
        cout << "Total Wins: " << wins << "/5" << endl;
    }
    else if (aiAlive > 0 && playerAlive == 0) {
        losses++;
        cout << "DEFEAT SUFFERED!" << endl;
        cout << "Total Losses: " << losses << endl;
    }
    else {
        cout << "BOTH TEAMS ELIMINATED - DRAW" << endl;
    }
    cout << string(50, '=') << endl << endl;

}

int main() {
    srand(time(0));
    Shop petShop;
    Team playerTeam;
    playerTeam.isPlayer = true;
    int gold = 10;
    int wins = 0;
    int losses = 0;
    int battleCount = 0;
    const int WIN_GOAL = 5;

    cout << "Welcome to Pet Shop Battle!" << endl;
    cout << "Win 5 battles to claim ultimate victory!" << endl << endl;

    while (true) {
        if (wins >= WIN_GOAL) {
            cout << string(50, '*') << endl;
            cout << "     CONGRATULATIONS CHAMPION!" << endl;
            cout << "     You have won " << wins << " battles!" << endl;
            cout << "     Final Record - Wins: " << wins << ", Losses: " << losses << endl;
            cout << string(50, '*') << endl;
            break;
        }

        cout << petShop << endl << playerTeam << endl;
        cout << "Gold: " << gold << "   Wins: " << wins << "/" << WIN_GOAL
            << "   Losses: " << losses << "   Battle: " << (battleCount + 1) << endl << endl;

        cout << "1. Buy pet (costs pet price)" << endl;
        cout << "2. Reroll shop (1 gold)" << endl;
        cout << "3. Sell Pet (1 gold gain)" << endl;
        cout << "4. Fight (Battle " << (battleCount + 1) << ")" << endl;
        cout << "5. Quit" << endl;
        cout << "Choice: ";

        int choice;
        cin >> choice;


        if (choice == 1) {
            cout << "Which pet? (1-3): ";
            int petIndex;
            cin >> petIndex;
            petIndex--;
            if (petIndex >= 0 && petIndex < 3) {
                Pet boughtPet = petShop.buyPet(petIndex);
                int petCost = boughtPet.getCost();
                if (gold >= petCost) {
                    playerTeam.addPet(boughtPet);
                    gold -= petCost;
                    cout << "Bought " << boughtPet.getName() << " for " << petCost << " gold!" << endl;
                }
                else {
                    cout << "Not enough gold!" << endl;
                }
            }
            else {
                cout << "Invalid pet number!" << endl;
            }
        }
        else if (choice == 2 && gold >= 1) {
            petShop.refreshShop();
            gold -= 1;
            cout << "Shop rerolled! (-1 gold)" << endl;
        }
        else if (choice == 3) {
            cout << "Which Slot? (0-4): ";
            int petIndex;
            cin >> petIndex;
            cin.ignore();
            if (petIndex >= 0 && petIndex < 5) {
                if (playerTeam.isSlotEmpty(petIndex)) {
                    cout << "No pet found in slot " << petIndex << "!" << endl;
                }
                else {
                    int sellValue = playerTeam.Pets[petIndex].getSellPrice();
                    playerTeam.removePet(petIndex);
                    gold += sellValue;
                    cout << "Sold pet for " << sellValue << " gold!" << endl;
                }
            }
            else {
                cout << "Invalid slot!" << endl;
            }
        }
        else if (choice == 4) {
            int alivePets = playerTeam.countAlivePets();
            if (alivePets == 0) {
                cout << "You need at least 1 pet to fight!" << endl;
            }
            else {
                battleCount++;
                Team aiTeam;
                aiTeam.isPlayer = false;
                aiTeam.generateRandomTeam(petShop.getAvailablePets(), battleCount);

                Team playerCopy(playerTeam);
                Team aiCopy(aiTeam);
                battlePhase(playerCopy, aiCopy, wins, losses);

                gold = 10;

            }
        }
        else if (choice == 5) {
            cout << "Thanks for playing!" << endl;
            cout << "Final Record - Wins: " << wins << ", Losses: " << losses << endl;
            break;
        }
        else {
            cout << "Invalid choice or not enough gold!" << endl;
        }

    }
    return 0;
}
