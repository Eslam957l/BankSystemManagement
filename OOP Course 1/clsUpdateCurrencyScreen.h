#pragma once
#include <iostream>
#include "clsCurrency.h"
#include "ClsInputValidation.h"
#include "clsScreen.h"
using namespace std;

class clsUpdateCurrencyScreen : protected clsScreen
{
private:

static float _ReadRate()
    {  
    cout << "\nEnter New Rate: ";
    float NewRate = 0;

    NewRate = ClsInputValidation::ReadDblNumber();
    return NewRate;
    }

static void _PrintCurrency(clsCurrency Currency)
{
    cout << "\nCurrency Card:\n";
    cout << "_____________________________\n";
    cout << "\nCountry    : " << Currency.GetCountry();
    cout << "\nCode       : " << Currency.GetCurrencyCode();
    cout << "\nName       : " << Currency.GetCurrencyName();
    cout << "\nRate(1$) = : " << Currency.GetRate();

    cout << "\n_____________________________\n";

}

public:

    static void ShowUpdateCurrency()
    {

        _DrawScreenHeader("\tUpdate Currency Screen");

        string CurrencyCode = "";

        cout << "\nPlease Enter Currency Code: ";
        CurrencyCode = ClsInputValidation::ReadString();

        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            cout << "\nCurrency is not found, choose another one: ";
            CurrencyCode = ClsInputValidation::ReadString();
        }

        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        _PrintCurrency(Currency);

        cout << "\nAre you sure you want to update the rate of this Currency y/n? ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {

            cout << "\n\nUpdate Currency Rate:";
            cout << "\n____________________\n";

            Currency.Update(_ReadRate());

            cout << "\nCurrency Rate Updated Successfully :-)\n";
            _PrintCurrency(Currency);


        }

    }
};

