#include "UI.h"
#include <iomanip>
#include <limits>
#include <thread>
#include <chrono>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace UI {

    void enableColors() {
#ifdef _WIN32
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut != INVALID_HANDLE_VALUE) {
            DWORD dwMode = 0;
            if (GetConsoleMode(hOut, &dwMode)) {
                dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
                SetConsoleMode(hOut, dwMode);
            }
        }
#endif
    }

    void clearScreen() {
        cout << RESET << "\033[2J\033[H";
    }

    void showSplashScreen() {
        clearScreen();
        cout << "\n\n";
        cout << PURPLE_BG << "  ======================================================  " << RESET << "\n";
        cout << PURPLE_BG << "  |                                                    |  " << RESET << "\n";
        cout << PURPLE_BG << "  |                  HELLO & WELCOME                   |  " << RESET << "\n";
        cout << PURPLE_BG << "  |                   PEDAL STATION                    |  " << RESET << "\n";
        cout << PURPLE_BG << "  |                 BIKE RENTAL SYSTEM                 |  " << RESET << "\n";
        cout << PURPLE_BG << "  |                                                    |  " << RESET << "\n";
        cout << PURPLE_BG << "  ======================================================  " << RESET << "\n";

        this_thread::sleep_for(chrono::seconds(2));
        clearScreen();
    }

    void printRoleMenu() {
        cout << "\n";
        cout << BLUE_BG << "  +--------------------------------------------------+  " << RESET << "\n";
        cout << BLUE_BG << "  |                    MAIN MENU                     |  " << RESET << "\n";
        cout << BLUE_BG << "  |                                                  |  " << RESET << "\n";
        cout << BLUE_BG << "  |                    1. Admin                      |  " << RESET << "\n";
        cout << BLUE_BG << "  |                    2. Customer                   |  " << RESET << "\n";
        cout << BLUE_BG << "  |                    0. Exit                       |  " << RESET << "\n";
        cout << BLUE_BG << "  |                                                  |  " << RESET << "\n";
        cout << BLUE_BG << "  +--------------------------------------------------+  " << RESET << "\n";
    }

    void printAdminMenu() {
        cout << "\n" << CYAN_BOLD;
        cout << "+--------------------------------------------------------------+" << endl;
        cout << "|             " << WHITE_BOLD << "PEDAL STATION - ADMIN CONTROL PANEL" << CYAN_BOLD << "              |" << endl;
        cout << "+----------------------------+---------------------------------+" << endl;
        cout << "|  " << WHITE_BOLD << "1." << RESET << " Add New Bike           " << CYAN_BOLD << "|  " << WHITE_BOLD << "7." << RESET << " View Rental Queue (FIFO)    " << CYAN_BOLD << "|" << endl;
        cout << "|  " << WHITE_BOLD << "2." << RESET << " Remove Bike            " << CYAN_BOLD << "|  " << WHITE_BOLD << "8." << RESET << " View Recent Returns (LIFO)  " << CYAN_BOLD << "|" << endl;
        cout << "|  " << WHITE_BOLD << "3." << RESET << " Update Bike Info       " << CYAN_BOLD << "|  " << WHITE_BOLD << "9." << RESET << " Pop Latest Return (Stack)   " << CYAN_BOLD << "|" << endl;
        cout << "|  " << WHITE_BOLD << "4." << RESET << " Search Bike (BST)      " << CYAN_BOLD << "| " << WHITE_BOLD << "10." << RESET << " Display BST (In/Preorder)   " << CYAN_BOLD << "|" << endl;
        cout << "|  " << WHITE_BOLD << "5." << RESET << " Rent a Bike            " << CYAN_BOLD << "| " << WHITE_BOLD << "11." << RESET << " Sort Bikes by Price (Merge) " << CYAN_BOLD << "|" << endl;
        cout << "|  " << WHITE_BOLD << "6." << RESET << " Return a Bike          " << CYAN_BOLD << "| " << WHITE_BOLD << "12." << RESET << " Display All Bikes & Counts  " << CYAN_BOLD << "|" << endl;
        cout << "+----------------------------+---------------------------------+" << endl;
        cout << "|  " << RED_BOLD << "0. Back to Main Menu" << CYAN_BOLD << "                                        |" << endl;
        cout << "+--------------------------------------------------------------+" << RESET << endl;
    }

    void printCustomerMenu() {
        cout << "\n" << CYAN_BOLD;
        cout << "+--------------------------------------------------+" << endl;
        cout << "|          " << WHITE_BOLD << "PEDAL STATION - CUSTOMER MENU" << CYAN_BOLD << "           |" << endl;
        cout << "+--------------------------------------------------+" << endl;
        cout << "|  " << WHITE_BOLD << "1." << RESET << " View All Available Bikes                     " << CYAN_BOLD << "|" << endl;
        cout << "|  " << WHITE_BOLD << "2." << RESET << " Search Bike Specs by ID (BST)                " << CYAN_BOLD << "|" << endl;
        cout << "|  " << WHITE_BOLD << "3." << RESET << " Sort Bikes by Price (Merge Sort)             " << CYAN_BOLD << "|" << endl;
        cout << "|  " << WHITE_BOLD << "4." << RESET << " Rent / Request a Bike                        " << CYAN_BOLD << "|" << endl;
        cout << "|  " << WHITE_BOLD << "5." << RESET << " Return a Bike                                " << CYAN_BOLD << "|" << endl;
        cout << "+--------------------------------------------------+" << endl;
        cout << "|  " << RED_BOLD << "0. Back to Main Menu" << CYAN_BOLD << "                            |" << endl;
        cout << "+--------------------------------------------------+" << RESET << endl;
    }

    void printHeader(const string& title) {
        cout << "\n" << CYAN_BOLD;
        cout << "==========================================================" << endl;
        cout << "   " << WHITE_BOLD << title << CYAN_BOLD << endl;
        cout << "==========================================================" << RESET << endl;
    }

    void printTableHeader() {
        cout << WHITE_BOLD << left
            << setw(6) << "ID"
            << setw(18) << "Name"
            << setw(14) << "Type"
            << setw(10) << "Price/Hr"
            << "Status" << RESET << endl;
        cout << CYAN_BOLD << "----------------------------------------------------------" << RESET << endl;
    }

    void printSuccess(const string& msg) {
        cout << GREEN_BOLD << "[OK] " << msg << RESET << endl;
    }

    void printError(const string& msg) {
        cout << RED_BOLD << "[ERROR] " << msg << RESET << endl;
    }

    void printInfo(const string& msg) {
        cout << YELLOW_BOLD << "[INFO] " << msg << RESET << endl;
    }

    int getValidInt(const string& prompt) {
        int val;
        while (true) {
            cout << WHITE_BOLD << prompt << RESET;
            if (cin >> val) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return val;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            printError("Invalid input! Please enter a valid integer number.");
        }
    }

    double getValidDouble(const string& prompt) {
        double val;
        while (true) {
            cout << WHITE_BOLD << prompt << RESET;
            if (cin >> val && val >= 0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return val;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            printError("Invalid input! Please enter a valid non-negative number.");
        }
    }

    string getNonEmptyString(const string& prompt) {
        string text;
        while (true) {
            cout << WHITE_BOLD << prompt << RESET;
            getline(cin, text);
            if (!text.empty()) {
                return text;
            }
            printError("Input cannot be empty. Please try again.");
        }
    }

    void pauseScreen() {
        cout << YELLOW_BOLD << "\nPress Enter to continue..." << RESET;
        cin.get();
    }
}