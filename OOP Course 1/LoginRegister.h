#pragma once
#include <iostream>
#include "ClsDate.h"
#include "clsUser.h"
using namespace std;

class LoginRegister 
{
private:
    
    clsDate _Date1;

    static string Function()
    {
     return clsDate::DateToString(clsDate());
    }

    static string Function2()
    {
        return clsDate::DateToString(clsDate::GetSystemDate());
    }

   
public:
    
    
    
    static string ConvertUserObjectToLine(clsUser CurrenetUser, string Seperator = "#//#")
    {
        string stLoginRecord = "";
        stLoginRecord += Function() + "  -  ";
        stLoginRecord += Function2() + Seperator;
        stLoginRecord += CurrenetUser.GetUserName() + Seperator;
        stLoginRecord += CurrenetUser.GetPassword() + Seperator;
        
       return stLoginRecord;
    }

    void AddDataLineToFile(string  stDataLine)
    {
        fstream MyFile;
        MyFile.open("LoginRegister.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }

    }


    static void _SaveCleintsDataToFile(vector <clsUser> vClients)
    {

        fstream MyFile;
        MyFile.open("LoginRegister.txt", ios::out);

        string DataLine;

        if (MyFile.is_open())
        {

            for (clsUser C : vClients)
            {
                DataLine = ConvertUserObjectToLine(C);
                MyFile << DataLine << endl;

            }

            MyFile.close();

        }

    }


};

