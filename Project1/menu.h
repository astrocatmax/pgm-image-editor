#include <iostream>
#include<fstream>
#include<string>

using namespace std;

#ifndef menu
#define menu

const int MaxMenuChoices = 20;

struct MenuChoice {
    string Text;
    int choiceID;
    int subMenuIndex;
    MenuChoice() {
        Text = "";
        subMenuIndex = -1;
        choiceID = -1;
    }
};

struct Menu {
    string MenuTitle;
    MenuChoice MenuChoices[MaxMenuChoices];
    int MenuSize = 0;
    void Present() {
        if (MenuSize == 0) {
            cout << "Menu under construction" << endl;
            return;
        }
        cout << "\033[2J\033[H";
        cout << "\t" << MenuTitle << endl;
        for (int i = 0; i < MenuSize; i++) {
            cout << i + 1 << ": " << MenuChoices[i].Text;
            if (MenuChoices[i].subMenuIndex >= 0)
                cout << "*";
            cout << endl;
        }
    }

    int getChoice() {
        int Choice;
        cout << "Make a Choice {Enter Menu Item ID}: ";
        cin >> Choice;
        return Choice;
    }

    int PresentMenu() {
        bool InvalidChoice = false;
        int Choice;
        if (MenuSize == 0)
            return -1;
        do {
            Present();
            if (InvalidChoice)
                cout << "Make a valid choice between " << 1
                << " and " << MenuSize << endl;
            Choice = getChoice();
            if (Choice < 1 || Choice > MenuSize)
                InvalidChoice = true;
        } while ((Choice < 1) || (Choice > MenuSize));
        return Choice;
    }
};

struct NestedMenu {
    Menu Menues[30];
    int MenuCount = 0;
    int getNextLevel(string S) {
        int NextLevel = 0;
        while (S[NextLevel] == '\t')
            NextLevel++;
        return NextLevel;
    }

    void LoadMenu(string MenuFile) {
        ifstream IN(MenuFile);
        if (!IN) {
            cout << "No Menu File" << endl;
            return;
        }
        int Level = 0, MenuID = 0;
        int SP = 0, MenuStack[15] = { 0 };
        int ItemID;
        string MenuItem;
        int NextLevel;
        int ItemCount = 0;
        if (!IN.eof()) {
            getline(IN, MenuItem);
            Menues[MenuID].MenuTitle = MenuItem;
        }
        while (!IN.eof()) {
            getline(IN, MenuItem);
            NextLevel = getNextLevel(MenuItem);
            MenuItem.erase(0, NextLevel);
            ItemID = stoi(MenuItem.substr(MenuItem.length() - 3));
            MenuItem.erase(MenuItem.length() - 3);
            if (NextLevel < Level) {
                ItemCount = Menues[MenuID].MenuSize++;
                Menues[MenuID].MenuChoices[ItemCount].Text = "Back ";
                Menues[MenuID].MenuChoices[ItemCount].subMenuIndex = MenuStack[SP - 1];
                Level += (NextLevel - Level);
                MenuID = MenuStack[--SP];
                ItemCount = Menues[MenuID].MenuSize++;
                Menues[MenuID].MenuChoices[ItemCount].Text = MenuItem;
                Menues[MenuID].MenuChoices[ItemCount].choiceID = ItemID;
            }
            else if (NextLevel > Level) {
                Level++;
                Menues[MenuID].MenuChoices[ItemCount].subMenuIndex = MenuCount + 1;
                MenuID = MenuStack[++SP] = ++MenuCount;
                ItemCount = Menues[MenuID].MenuSize;
                Menues[MenuID].MenuTitle = MenuItem;
            }
            else {
                ItemCount = Menues[MenuID].MenuSize++;
                Menues[MenuID].MenuChoices[ItemCount].Text = MenuItem;
                Menues[MenuID].MenuChoices[ItemCount].choiceID = ItemID;
            }
        }
        if (Menues[MenuID].MenuSize < MenuCount)
            Menues[MenuID].MenuSize = MenuCount;
        IN.close();
    }
    NestedMenu(string FileName) {
        LoadMenu(FileName);
    }
    int presentMenu() {
        int choice;
        int MenuID;
        int subMenuIndex = 0;
        do {
            MenuID = subMenuIndex;
            choice = Menues[MenuID].PresentMenu() - 1;
            subMenuIndex = Menues[MenuID].MenuChoices[choice].subMenuIndex;
        } while (subMenuIndex > -1);
        return Menues[MenuID].MenuChoices[choice].choiceID;
    }
};


#endif
