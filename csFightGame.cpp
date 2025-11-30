#include <string>
#include <iostream>
#include <cstdlib>
#include <windows.h>
#include <iomanip>

using namespace std;

void clearScreen()
{
    system("cls");
}

void showStatus(const string &playerName, int hp, int armor, int playerLevel, int weaponDamage)
{
    cout << "---------------------------" << endl;
    cout << " Player: " << playerName << endl;
    cout << " Level : " << playerLevel << endl;
    cout << " HP    : " << hp << endl;
    cout << " Armor : " << armor << endl;
    cout << " Damage: " << weaponDamage << endl;
    cout << "---------------------------" << endl;
}

void showEnemyInfo(const string &enemyName, int enemyLevel, int enemyHP, int enemyArmor, int enemyWeaponDamage, int enemyAttackMultiplier)
{
    cout << "---------------------------" << endl;
    cout << " Enemy: " << enemyName << endl;
    cout << " Level: " << enemyLevel << endl;
    cout << " HP   : " << enemyHP << endl;
    cout << " Armor: " << enemyArmor << endl;
    cout << " Damage (per attack): " << enemyWeaponDamage * enemyAttackMultiplier << endl;
    cout << "---------------------------" << endl;
}

void strongAttack(int &swordDamage, int &strongMultiplier, int &stamina, int &enemyHP, bool scytheChosen)
{
    stamina -= 15;
    int totalDamage = swordDamage * strongMultiplier;
    if (scytheChosen)
    {
        totalDamage = static_cast<int>(totalDamage * 1.40);
        cout << "[Scythe of the Reaper] bonus damage! ";
    }
    enemyHP -= totalDamage;
}

void normalAttack(int &swordDamage, int &normalMultiplier, int &stamina, int &enemyHP, bool scytheChosen)
{
    stamina -= 10;
    int totalDamage = swordDamage * normalMultiplier;
    if (scytheChosen)
    {
        totalDamage = static_cast<int>(totalDamage * 1.40);
        cout << "[Scythe of the Reaper] bonus damage! ";
    }
    enemyHP -= totalDamage;
}

void scaleEnemyHP(int &enemyHP, int enemyArmor)
{
    enemyHP = enemyArmor * (enemyHP / 5);
}

void takeDamage(int &hp, int &enemyWeaponDamage)
{
    if (hp > 50)
    {
        hp -= enemyWeaponDamage;
    }
    else
    {
        int received = static_cast<int>(enemyWeaponDamage * 0.7);
        hp -= received;
    }
}

void setupLevel1(string &enemyName, int &enemyArmor, int &enemyWeaponDamage, int &enemyLevel, int &enemyAttackMultiplier)
{
    enemyName = "Traymen Hunt";
    enemyArmor = 5;
    enemyWeaponDamage = 12;
    enemyLevel = 4;
    enemyAttackMultiplier = 1;
}

void setupLevel2(string &enemyName, int &enemyArmor, int &enemyWeaponDamage, int &enemyLevel, int &enemyAttackMultiplier)
{
    enemyName = "Gladiator";
    enemyArmor = 7;
    enemyWeaponDamage = 16;
    enemyLevel = 8;
    enemyAttackMultiplier = 1;
}

void setupLevel3(string &enemyName, int &enemyArmor, int &enemyWeaponDamage, int &enemyLevel, int &enemyAttackMultiplier)
{
    enemyName = "Kratos";
    enemyArmor = 10;
    enemyWeaponDamage = 20;
    enemyLevel = 10;
    enemyAttackMultiplier = 1;
}

void calculateGold(int &hp, int &goldTotal)
{
    int gained = static_cast<int>(hp * 2);
    goldTotal += gained;
    cout << "\nYou earned " << gained << " gold from the battle. Total Gold: " << goldTotal << endl;
}

void shopLevel1(int &hp, int &swordDamage, int &choice, int &goldTotal)
{
    clearScreen();
    cout << "\n****************************" << endl;
    cout << "       SHOP - LEVEL 1      " << endl;
    cout << "****************************" << endl;
    cout << "Total Gold: " << goldTotal << endl;
    cout << "1 - Health Potion (+20 HP)    - 20 Gold" << endl;
    cout << "2 - Sharpen Sword (+10 Damage)- 24 Gold" << endl;
    cout << "0 - Exit Shop" << endl;
    cout << "****************************" << endl;

    if (goldTotal < 20)
    {
        cout << "Not enough gold! Shopping unavailable." << endl;
        Sleep(1000);
        return;
    }

    cout << "Please enter your choice (0 to exit): ";
    cin >> choice;

    if (choice == 1)
    {
        if (goldTotal >= 20)
        {
            hp += 20;
            goldTotal -= 20;
            cout << "HP increased by 20. Remaining Gold: " << goldTotal << endl;
        }
        else
        {
            cout << "Not enough gold to buy this item." << endl;
        }
    }
    else if (choice == 2)
    {
        if (goldTotal >= 24)
        {
            swordDamage += 10;
            goldTotal -= 24;
            cout << "Sword damage increased by 10. Remaining Gold: " << goldTotal << endl;
        }
        else
        {
            cout << "Not enough gold to buy this item." << endl;
        }
    }
    else if (choice == 0)
    {
        cout << "Exited the shop without buying." << endl;
    }
    else
    {
        cout << "Invalid selection." << endl;
    }
    cout << "****************************" << endl;
    Sleep(1000);
}

void shopLevel2(int &hp, int &swordDamage, int &choice, bool &scytheChosen, int &goldTotal)
{
    clearScreen();
    cout << "\n****************************" << endl;
    cout << "       SHOP - LEVEL 2      " << endl;
    cout << "     Blessing Selection    " << endl;
    cout << "****************************" << endl;
    cout << "Total Gold: " << goldTotal << endl;
    cout << "1 - Large Health Potion (+35 HP)     - 30 Gold" << endl;
    cout << "2 - Superior Sharpen (+20 Damage)    - 40 Gold" << endl;
    cout << "3 - Buy Scythe of the Reaper (+40% damage bonus) - 60 Gold" << endl;
    cout << "0 - Exit Shop" << endl;
    cout << "****************************" << endl;

    if (goldTotal < 30)
    {
        cout << "Not enough gold! Shopping unavailable." << endl;
        Sleep(1000);
        return;
    }

    cout << "Please enter your choice (0 to exit): ";
    cin >> choice;

    if (choice == 1)
    {
        if (goldTotal >= 30)
        {
            hp += 35;
            goldTotal -= 30;
            cout << "HP increased by 35. Remaining Gold: " << goldTotal << endl;
        }
        else
        {
            cout << "Not enough gold (requires 30)." << endl;
        }
    }
    else if (choice == 2)
    {
        if (goldTotal >= 40)
        {
            swordDamage += 20;
            goldTotal -= 40;
            cout << "Sword damage increased by 20. Remaining Gold: " << goldTotal << endl;
        }
        else
        {
            cout << "Not enough gold (requires 40)." << endl;
        }
    }
    else if (choice == 3)
    {
        if (goldTotal >= 60)
        {
            scytheChosen = true;
            goldTotal -= 60;
            cout << "Scythe of the Reaper selected. Damage increased by 40%! Remaining Gold: " << goldTotal << endl;
        }
        else
        {
            cout << "Not enough gold (requires 60)." << endl;
        }
    }
    else if (choice == 0)
    {
        cout << "Exited the shop without buying." << endl;
    }
    else
    {
        cout << "Invalid selection." << endl;
    }
    cout << "****************************" << endl;
    Sleep(1000);
}

void restoreStamina(int &stamina)
{
    const int RECOVER = 5;
    stamina += RECOVER;
    if (stamina > 100)
        stamina = 100;
    cout << "Stamina +" << RECOVER << ". Current Stamina: " << stamina << endl;
}

int main()
{
    string playerName;
    bool scytheChosen = false;
    bool inArena = false;
    bool waiting = false;
    bool enemy1 = true, enemy2 = false, enemy3 = false;
    int shopChoice;
    int hp = 100, armor = 5, playerLevel = 1;
    int swordDamage = 10, normalMultiplier = 1, strongMultiplier = 2;
    int stamina = 100, goldTotal = 0;
    char startChoice;

    string enemyName;
    int enemyHP = 100;
    int enemyArmor;
    int enemyWeaponDamage;
    int enemyLevel;
    int enemyAttackMultiplier;

    int attackChoice;

    clearScreen();
    cout << "****************************" << endl;
    cout << "   The Arena: Game Starting " << endl;
    cout << "****************************" << endl;
    Sleep(2000);

    cout << "Enter your name: " << endl;
    cin >> playerName;

    clearScreen();
    cout << "****************************" << endl;
    cout << "Choose an action:" << endl;
    cout << "1 - Wait a while (rest)" << endl;
    cout << "2 - Enter the Arena (fight)" << endl;
    cout << "****************************" << endl;
    cin >> startChoice;

    if (startChoice == '1')
    {
        clearScreen();
        cout << "You take a seat and wait for a while." << endl;
        waiting = true;
    }
    else
    {
        clearScreen();
        cout << "Descending into the arena..." << endl;
        waiting = false;
        inArena = true;
    }

    Sleep(1000);

    while (waiting)
    {
        clearScreen();
        cout << "****************************" << endl;
        cout << "Do you prefer to wait or fight?" << endl;
        cout << "1 - Keep Waiting" << endl;
        cout << "2 - Prepare to Fight" << endl;
        cout << "****************************" << endl;
        int wChoice;
        cin >> wChoice;
        if (wChoice == 1)
        {
            cout << "You rest a bit..." << endl;
            Sleep(1000);
            waiting = true;
        }
        else if (wChoice == 2)
        {
            cout << "Preparing for battle..." << endl;
            Sleep(1000);
            waiting = false;
            inArena = true;
        }
        else
        {
            cout << "Invalid choice. You keep resting..." << endl;
            Sleep(1000);
            waiting = true;
        }
    }

    clearScreen();
    cout << "\n--- Player Status ---" << endl;
    showStatus(playerName, hp, armor, playerLevel, swordDamage);

    setupLevel1(enemyName, enemyArmor, enemyWeaponDamage, enemyLevel, enemyAttackMultiplier);
    scaleEnemyHP(enemyHP, enemyArmor);

    cout << "\n--- Enemy Info ---" << endl;
    showEnemyInfo(enemyName, enemyLevel, enemyHP, enemyArmor, enemyWeaponDamage, enemyAttackMultiplier);
    Sleep(2000);

    cout << "--- Battle 1 Started ---" << endl;
    while (enemy1)
    {
        clearScreen();
        cout << "****************************" << endl;
        cout << "---Battle 1: " << playerName << " vs " << enemyName << " ---" << endl;
        cout << "****************************" << endl;
        cout << "\n-- Your Move --" << endl;
        cout << "HP: " << hp << " | Stamina: " << stamina << endl;
        cout << "Enemy HP: " << enemyHP << endl;
        cout << "1 - Normal Attack (-10 Stamina)    2 - Strong Attack (-15 Stamina)" << endl;
        cout << "Choice: ";
        cin >> attackChoice;

        bool didAttack = false;
        if (attackChoice == 1)
        {
            if (stamina >= 10)
            {
                normalAttack(swordDamage, normalMultiplier, stamina, enemyHP, scytheChosen);
                didAttack = true;
            }
            else
            {
                cout << "!!! NOT ENOUGH STAMINA! Normal attack needs 10 stamina." << endl;
            }
        }
        else if (attackChoice == 2)
        {
            if (stamina >= 15)
            {
                strongAttack(swordDamage, strongMultiplier, stamina, enemyHP, scytheChosen);
                didAttack = true;
            }
            else
            {
                cout << "!!! NOT ENOUGH STAMINA! Strong attack needs 15 stamina." << endl;
            }
        }
        else
        {
            cout << "Invalid choice. No attack performed." << endl;
        }

        if (didAttack)
        {
            cout << "Enemy's new HP: " << enemyHP << endl;
        }

        restoreStamina(stamina);

        Sleep(500);

        if (enemyHP <= 0 && hp > 0)
        {
            clearScreen();
            cout << "****************************" << endl;
            cout << "CONGRATULATIONS! You defeated the first enemy." << endl;
            cout << "****************************" << endl;
            calculateGold(hp, goldTotal);
            shopLevel1(hp, swordDamage, shopChoice, goldTotal);
            cout << "Proceeding to the next enemy... (2 seconds)" << endl;
            Sleep(2000);
            stamina = 100;
            enemy1 = false;
            enemy2 = true;
            continue;
        }
        else if (hp <= 0)
        {
            clearScreen();
            cout << "****************************" << endl;
            cout << "You have been defeated. Exiting arena..." << endl;
            cout << "****************************" << endl;
            enemy1 = false;
            enemy2 = false;
            continue;
        }

        cout << "\n-- Enemy's Turn --" << endl;
        takeDamage(hp, enemyWeaponDamage);
        cout << "Your new HP: " << hp << endl;

        Sleep(500);

        if (hp <= 0)
        {
            clearScreen();
            cout << "****************************" << endl;
            cout << "You have been defeated. Exiting arena..." << endl;
            cout << "****************************" << endl;
            enemy1 = false;
            enemy2 = false;
        }
    }

    if (!enemy2)
        return 0;

    clearScreen();
    cout << "\n--- Player Status ---" << endl;
    showStatus(playerName, hp, armor, playerLevel, swordDamage);

    setupLevel2(enemyName, enemyArmor, enemyWeaponDamage, enemyLevel, enemyAttackMultiplier);
    enemyHP = 100;
    scaleEnemyHP(enemyHP, enemyArmor);

    cout << "\n--- Enemy Info ---" << endl;
    showEnemyInfo(enemyName, enemyLevel, enemyHP, enemyArmor, enemyWeaponDamage, enemyAttackMultiplier);
    Sleep(2000);

    cout << "--- Battle 2 Started ---" << endl;
    while (enemy2)
    {
        clearScreen();
        cout << "****************************" << endl;
        cout << "---Battle 2: " << playerName << " vs " << enemyName << " ---" << endl;
        cout << "****************************" << endl;
        cout << "\n-- Your Move --" << endl;
        cout << "HP: " << hp << " | Stamina: " << stamina << endl;
        cout << "Enemy HP: " << enemyHP << endl;
        cout << "1 - Normal Attack (-10 Stamina)    2 - Strong Attack (-15 Stamina)" << endl;
        cout << "Choice: ";
        cin >> attackChoice;

        bool didAttack = false;
        if (attackChoice == 1)
        {
            if (stamina >= 10)
            {
                normalAttack(swordDamage, normalMultiplier, stamina, enemyHP, scytheChosen);
                didAttack = true;
            }
            else
            {
                cout << "!!! NOT ENOUGH STAMINA! Normal attack needs 10 stamina." << endl;
            }
        }
        else if (attackChoice == 2)
        {
            if (stamina >= 15)
            {
                strongAttack(swordDamage, strongMultiplier, stamina, enemyHP, scytheChosen);
                didAttack = true;
            }
            else
            {
                cout << "!!! NOT ENOUGH STAMINA! Strong attack needs 15 stamina." << endl;
            }
        }
        else
        {
            cout << "Invalid choice. No attack performed." << endl;
        }

        if (didAttack)
        {
            cout << "Enemy's new HP: " << enemyHP << endl;
        }

        restoreStamina(stamina);

        Sleep(500);

        if (enemyHP <= 0 && hp > 0)
        {
            clearScreen();
            cout << "****************************" << endl;
            cout << "CONGRATULATIONS! You defeated the second enemy." << endl;
            cout << "****************************" << endl;
            calculateGold(hp, goldTotal);
            shopLevel2(hp, swordDamage, shopChoice, scytheChosen, goldTotal);
            cout << "Proceeding to the final enemy... Kratos awaits!" << endl;
            Sleep(2000);
            stamina = 100;
            playerLevel = 2;
            enemy2 = false;
            enemy3 = true;
            continue;
        }
        else if (hp <= 0)
        {
            clearScreen();
            cout << "****************************" << endl;
            cout << "You have been defeated. Exiting arena..." << endl;
            cout << "****************************" << endl;
            enemy2 = false;
            continue;
        }

        cout << "\n-- Enemy's Turn --" << endl;
        takeDamage(hp, enemyWeaponDamage);
        cout << "Your new HP: " << hp << endl;

        Sleep(500);

        if (hp <= 0)
        {
            clearScreen();
            cout << "****************************" << endl;
            cout << "You have been defeated. Exiting arena..." << endl;
            cout << "****************************" << endl;
            enemy2 = false;
        }
    }

    if (!enemy3)
        return 0;

    clearScreen();
    cout << "\n--- Player Status ---" << endl;
    showStatus(playerName, hp, armor, playerLevel, swordDamage);

    setupLevel3(enemyName, enemyArmor, enemyWeaponDamage, enemyLevel, enemyAttackMultiplier);
    enemyHP = 100;
    scaleEnemyHP(enemyHP, enemyArmor);

    cout << "\n--- Enemy Info ---" << endl;
    showEnemyInfo(enemyName, enemyLevel, enemyHP, enemyArmor, enemyWeaponDamage, enemyAttackMultiplier);
    Sleep(2000);

    cout << "--- FINAL BATTLE: vs Kratos ---" << endl;
    while (enemy3)
    {
        clearScreen();
        cout << "****************************" << endl;
        cout << "---Battle 3: " << playerName << " vs " << enemyName << " ---" << endl;
        cout << "****************************" << endl;
        cout << "\n-- Your Move --" << endl;
        cout << "HP: " << hp << " | Stamina: " << stamina << endl;
        cout << "Enemy HP: " << enemyHP << endl;
        cout << "1 - Normal Attack (-10 Stamina)    2 - Strong Attack (-15 Stamina)" << endl;
        cout << "Choice: ";
        cin >> attackChoice;

        bool didAttack = false;
        if (attackChoice == 1)
        {
            if (stamina >= 10)
            {
                normalAttack(swordDamage, normalMultiplier, stamina, enemyHP, scytheChosen);
                didAttack = true;
            }
            else
            {
                cout << "!!! NOT ENOUGH STAMINA! Normal attack needs 10 stamina." << endl;
            }
        }
        else if (attackChoice == 2)
        {
            if (stamina >= 15)
            {
                strongAttack(swordDamage, strongMultiplier, stamina, enemyHP, scytheChosen);
                didAttack = true;
            }
            else
            {
                cout << "!!! NOT ENOUGH STAMINA! Strong attack needs 15 stamina." << endl;
            }
        }
        else
        {
            cout << "Invalid choice. No attack performed." << endl;
        }

        if (didAttack)
        {
            cout << "Enemy's new HP: " << enemyHP << endl;
        }

        restoreStamina(stamina);

        Sleep(500);

        if (enemyHP <= 0 && hp > 0)
        {
            clearScreen();
            cout << "****************************" << endl;
            cout << "!!! CONGRATULATIONS, YOU WON! You defeated Kratos !!!" << endl;
            cout << "****************************" << endl;
            calculateGold(hp, goldTotal);
            playerLevel = 3;
            enemy3 = false;
            continue;
        }
        else if (hp <= 0)
        {
            clearScreen();
            cout << "****************************" << endl;
            cout << "You have been defeated by the final enemy. Exiting arena..." << endl;
            cout << "****************************" << endl;
            enemy3 = false;
            continue;
        }

        cout << "\n-- Enemy's Turn --" << endl;
        takeDamage(hp, enemyWeaponDamage);
        cout << "Your new HP: " << hp << endl;

        Sleep(500);

        if (hp <= 0)
        {
            clearScreen();
            cout << "****************************" << endl;
            cout << "You have been defeated by the final enemy. Exiting arena..." << endl;
            cout << "****************************" << endl;
            enemy3 = false;
        }
    }

    clearScreen();
    cout << "\n****************************" << endl;
    cout << " GAME OVER " << endl;
    cout << " Player: " << playerName << endl;
    cout << " Final Level: " << playerLevel << endl;
    cout << " Final Gold : " << goldTotal << endl;
    cout << "****************************" << endl;

    return 0;
}
