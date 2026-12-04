#pragma once
#include <iostream>
#include <string>
using namespace std;

namespace UI {
    const string RESET = "\033[0m";
    const string BOLD = "\033[1m";
    const string CYAN_BOLD = "\033[1;36m";
    const string GREEN_BOLD = "\033[1;32m";
    const string RED_BOLD = "\033[1;31m";
    const string YELLOW_BOLD = "\033[1;33m";
    const string WHITE_BOLD = "\033[1;37m";

    const string PURPLE_BG = "\033[48;2;91;44;178m\033[1;97m";
    const string BLUE_BG = "\033[48;2;31;91;184m\033[1;97m";

    void enableColors();
    void clearScreen();
    void showSplashScreen();
    void printRoleMenu();
    void printAdminMenu();
    void printCustomerMenu();

    void printHeader(const string& title);
    void printTableHeader();
    void printSuccess(const string& msg);
    void printError(const string& msg);
    void printInfo(const string& msg);

    int getValidInt(const string& prompt);
    double getValidDouble(const string& prompt);
    string getNonEmptyString(const string& prompt);
    void pauseScreen();
}