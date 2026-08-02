#pragma once
#include <iostream>
#include <iomanip>
#include "ClsBankClient.h"
#include "ClsInputValidation.h"
#include "clsScreen.h"
#include "clsClientsList.h"
#include "clsAddNewClient.h"
#include "clsDeleteClients.h"
#include "clsUpdateClient.h"
#include "clsTransactionScreen.h"
#include "clsFindClientInfo.h"
#include "clsMangeUsersMenue.h"
#include "clsLoginRegister.h"
#include "clsCurrencyExChange.h"
#include "Global.h"

using namespace std;

    class clsMainScreen :protected clsScreen
    {


    private:
        enum enMainMenueOptions {
            eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
            eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
            eManageUsers = 7, eLoginRegister = 8, eCurrency ,eExit = 10
        };

        static short _ReadMainMenueOption()
        {
            cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 10]? ";
            short Choice = ClsInputValidation::ReadIntNumberBetween(1, 10, "Enter Number between 1 to 10? ");
            return Choice;
        }

        static  void _GoBackToMainMenue()
        {
            cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

            cout << "\npress Enter to Continue...";
            cin.ignore();
            cin.get();

            ShowMainMenue();
        }

        static void _ShowAllClientsScreen()
        {
           clsClientsList::ShowClientsList();
        }

        static void _ShowAddNewClientsScreen()
        { 
            AddNewClients::AddNewClient();
        }

        static void _ShowDeleteClientScreen()
        {
            clsDeleteClients::DeleteClient();

        }

        static void _ShowUpdateClientScreen()
        {
            clsUpdateClinets::UpdateClient();

        }

        static void _ShowFindClientScreen()
        {
            clsFindClientInfo::ShowFindClientScreen();

        }

        static void _ShowTransactionsMenue()
        {
            clsTransactionsScreen::ShowTransactionsMenue();
        }

        static void _ShowManageUsersMenue()
        {
            clsMangeUsersMenue::ShowManageUsersMenue();
        }

        static void _ShowLoginRegisterScreen()
        {
            clsLoginRegister::ShowLoginRegisterScreen();
        }

        static void _ShowCurrencyScreen()
        {
            clsCurrencyExChange::ShowCurrency();
        }

        static void _Logout()
        {
            CurrentUser = clsUser::Find("", "");
        }

        static void _PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
        {
            switch (MainMenueOption)
            {
            case enMainMenueOptions::eListClients:
            {
                system("cls");
                _ShowAllClientsScreen();
                _GoBackToMainMenue();
                break;
            }

            case enMainMenueOptions::eAddNewClient:
                system("cls");
                _ShowAddNewClientsScreen();
                _GoBackToMainMenue();
                break;

            case enMainMenueOptions::eDeleteClient:
                system("cls");
                _ShowDeleteClientScreen();
                _GoBackToMainMenue();
                break;

            case enMainMenueOptions::eUpdateClient:
                system("cls");
                _ShowUpdateClientScreen();
                _GoBackToMainMenue();
                break;

            case enMainMenueOptions::eFindClient:
                system("cls");
                _ShowFindClientScreen();
                _GoBackToMainMenue();
                break;

            case enMainMenueOptions::eShowTransactionsMenue:
                system("cls");
                _ShowTransactionsMenue();
                _GoBackToMainMenue();
                break;

            case enMainMenueOptions::eManageUsers:
                system("cls");
                _ShowManageUsersMenue();
                _GoBackToMainMenue();
                break;

            case enMainMenueOptions::eLoginRegister:
                system("cls");
                _ShowLoginRegisterScreen();
                _GoBackToMainMenue();

            case enMainMenueOptions::eCurrency:
                system("cls");
                _ShowCurrencyScreen();
                _GoBackToMainMenue();

            case enMainMenueOptions::eExit:
                system("cls");
                

                break;
            }

        }


     
    public:

        static void ShowMainMenue()
        {

            system("cls");
            _DrawScreenHeader("\t\tMain Screen");

            cout << setw(37) << left << "" << "===========================================\n";
            cout << setw(37) << left << "" << "\t\t\tMain Menue\n";
            cout << setw(37) << left << "" << "===========================================\n";
            cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
            cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
            cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
            cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
            cout << setw(37) << left << "" << "\t[5] Find Client.\n";
            cout << setw(37) << left << "" << "\t[6] Transactions.\n";
            cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
            cout << setw(37) << left << "" << "\t[8] Login Register.\n";
            cout << setw(37) << left << "" << "\t[9] Currency ExChange.\n";
            cout << setw(37) << left << "" << "\t[10] Logout.\n";
            cout << setw(37) << left << "" << "===========================================\n";

            _PerfromMainMenueOption((enMainMenueOptions)_ReadMainMenueOption());
        }

    };
