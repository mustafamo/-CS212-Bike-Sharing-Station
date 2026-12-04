

#include "StationSystem.h"

void runAdminMenu(StationSystem& station) {
    int choice = -1;
    do {
        UI::printAdminMenu();
        choice = UI::getValidInt("Enter Admin choice (0-12): ");

        switch (choice) {
        case 1:  station.addBike(); break;
        case 2:  station.removeBike(); break;
        case 3:  station.updateBike(); break;
        case 4:  station.searchBike(); break;
        case 5:  station.rentBike(); break;
        case 6:  station.returnBike(); break;
        case 7:  station.viewRentalQueue(); break;
        case 8:  station.viewRecentReturns(); break;
        case 9:  station.popLatestReturn(); break;
        case 10: station.displayBSTTraversals(); break;
        case 11: station.sortBikesByPrice(); break;
        case 12: station.displayAllBikes(); break;
        case 0:  UI::printInfo("Returning to Main Menu..."); break;
        default: UI::printError("Invalid choice! Select 0 to 12."); break;
        }
        if (choice != 0) UI::pauseScreen();
    } while (choice != 0);
}

void runCustomerMenu(StationSystem& station) {
    int choice = -1;
    do {
        UI::printCustomerMenu();
        choice = UI::getValidInt("Enter Customer choice (0-5): ");

        switch (choice) {
        case 1: station.displayAllBikes(); break;
        case 2: station.searchBike(); break;
        case 3: station.sortBikesByPrice(); break;
        case 4: station.rentBike(); break;
        case 5: station.returnBike(); break;
        case 0: UI::printInfo("Returning to Main Menu..."); break;
        default: UI::printError("Invalid choice! Select 0 to 5."); break;
        }
        if (choice != 0) UI::pauseScreen();
    } while (choice != 0);
}

int main() {
    UI::enableColors();
    UI::showSplashScreen();

    StationSystem station;
    station.seedSampleData();

    const string ADMIN_PASSWORD = "nada123";
    int role = -1;

    do {
        UI::printRoleMenu();
        role = UI::getValidInt("Select your role (0-2): ");

        if (role == 1) {
            string pass = UI::getNonEmptyString("Enter Admin Password: ");
            if (pass == ADMIN_PASSWORD) {
                UI::printSuccess("Access Granted! Welcome, Admin.");
                runAdminMenu(station);
            }
            else {
                UI::printError("Wrong Password! Access Denied.");
                UI::pauseScreen();
            }
        }
        else if (role == 2) {
            UI::printSuccess("Welcome, Customer!");
            runCustomerMenu(station);
        }
        else if (role == 0) {
            UI::printSuccess("Exiting Pedal Station. Goodbye!");
        }
        else {
            UI::printError("Invalid choice! Select 0, 1, or 2.");
            UI::pauseScreen();
        }

    } while (role != 0);

    return 0;
}