#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsDate.h"
#include "clsUser.h"
using namespace std;

class clsLoginRegister : protected clsScreen
{
private:

    static void _PrintLoginRegisterLine(clsUser::stLoginRegisterRecord LoginRegisterRecord)
    {
        cout << "\t | " << setw(25) << left << clsDate::GetSystemDateTimeString();
        cout << "| " << setw(12) << left << LoginRegisterRecord.UserName;
        cout << "| " << setw(10) << left << LoginRegisterRecord.Password;
        cout << "| " << setw(12) << left << LoginRegisterRecord.Permissions;
    }

public:
    static void ShowLoginRegisterScreen()
    {

        if (!CheckAccessRights(clsUser::enPermissions::eLoginRegister))
        {
            return;
        }

        vector <clsUser::stLoginRegisterRecord> vLoginRegisterRecord = clsUser::GetLoginRegisterList();

        string Title = "\t  Login Register List Screen";
        string SubTitle = "\t    (" + to_string(vLoginRegisterRecord.size()) + ") Record(s).";
        _DrawScreenHeader(Title, SubTitle);

        cout << "\t_____________________________________________________________";
        cout << "___________________________\n" << endl;

        cout << "\t | " << left << setw(25) << "Date/Time";
        cout << "| " << left << setw(12) << "UserName";
        cout << "| " << left << setw(10) << "Password";
        cout << "| " << left << setw(12) << "Permissions";

        cout << "\n\t_____________________________________________________________";
        cout << "___________________________\n" << endl;

        if (vLoginRegisterRecord.size() == 0)
            cout << "\t\t\t\tNo Records Available In the System!";
        else
            for (clsUser::stLoginRegisterRecord LoginRegisterRecord : vLoginRegisterRecord)
            {
                _PrintLoginRegisterLine(LoginRegisterRecord);
                cout << endl;
            }

        cout << "\n\t_____________________________________________________________";
        cout << "___________________________\n" << endl;
    }

};

