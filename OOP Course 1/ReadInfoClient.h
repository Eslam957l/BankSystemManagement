#pragma once
#include <iostream>
#include "ClsBankClient.h"
#include "ClsInputValidation.h"
using namespace std;


void ReadClientInfo(clsBankClient& Client)
{
    cout << "Enter FirstName: ";
    Client.GetFirstName() = ClsInputValidation::ReadString();

    cout << "Enter LastName: ";
    Client.GetLastName() = ClsInputValidation::ReadString();

    cout << "Enter Email: ";
    Client.Email() = ClsInputValidation::ReadString();

    cout << "Enter Phone: ";
    Client.GetPhone() = ClsInputValidation::ReadString();

    cout << "Enter Password: ";
    Client.GetPinCode() = ClsInputValidation::ReadString();

    cout << "Enter Balance: ";
    Client.GetAccountBalance() = ClsInputValidation::ReadDblNumber();

}

