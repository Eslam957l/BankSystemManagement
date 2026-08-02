#pragma once
#include <iostream>
#include "ClsDate.h"
using namespace std;

class clsTemplete
{ 
	public:

		template <typename T> static T IsNumberBetween(T Number, T From, T To)
		{
			if (Number >= From && Number <= To)
				return true;
			else
				return false;

		}

		template <typename F> static F IsDateBetween(F Date, F From, F To)
		{
			if ((clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
				&&
				(clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
				)
			{
				return true;
			}

			if ((clsDate::IsDate1AfterDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
				&&
				(clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
				)
			{
				return true;
			}

			return false;
		}

		template <typename G> static G ReadNumber(G ErrorMessage = "Invalid Number, Enter Again\n")
		{
			G Number;
			while (!(cin >> Number)) {
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << ErrorMessage;
			}
			return Number;
		}

		template <typename O> static O ReadNumberBetween(O From, O To, O ErrorMessage = "Number is not within range, Enter again: \n")
		{
			O Number = ReadNumber();

			while (!IsNumberBetween(Number, From, To))
			{
				cout << ErrorMessage;
				Number = ReadNumber();
			}
			return Number;
		}

		static bool IsValideDate(clsDate Date)
		{
			return	clsDate::IsValidDate(Date);
		}

		static string ReadString()
		{
			string S1 = "";

			getline(cin >> ws, S1);

			return S1;

		}

};