#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsMainscreen.h"
#include "clsUser.h"
#include "Global.h"
#include <iomanip>
#include "LoginRegister.h"
using namespace std;

class clsLoginScreen : protected clsScreen
{
private:


	static bool _Login()
	{
		bool LoginFailed = false;
		short FailedCount = 0;
		string UserName, Password;

		do
		{

			if (LoginFailed)
			{
				FailedCount++;
				cout << "\nInValid UserName/Password\n";
				cout << "You have " << (3 - FailedCount) << " Trials to login\n";

			}

			if (FailedCount == 3)
			{
				cout << "\nYou are looked after 3 trials\n";
				return false;
			}

			cout << "\nEnter UserName: ";
			cin >> UserName;

			cout << "Enter Password: ";
			cin >> Password;
			cout << endl;

			CurrentUser = clsUser::Find(UserName, Password);
			
			LoginFailed = CurrentUser.IsEmpty();



		} while (LoginFailed);

		CurrentUser.RegisterLogIn();
		clsMainScreen::ShowMainMenue();
		
	
	}
 
public:

	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("\t  Login Screen");
		return _Login();

	}


};

