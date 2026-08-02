
#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "ClsString.h"
#include <fstream>
#include <vector>

    using namespace std;

    class clsBankClient :public clsPerson
    {
    private:

        enum enMode { EmptyMode = 0, UpdateMode = 1 ,AddNewMode = 2};
        enMode _Mode;
        string _AccountNumber;
        string _PinCode;
        bool   _MarkedForDelete = false;
        int _AccountBalance;

        struct stTransferLog;

        static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
        {
            vector <string> vClientData;

            vClientData = ClsString::Split(Line, Seperator);

            return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
                vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));

        }

        static clsBankClient _GetEmptyClientObject()
        {
            return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
        }

        static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
        {

            string stClientRecord = "";
            stClientRecord += Client.GetFirstName() + Seperator;
            stClientRecord += Client.GetLastName() + Seperator;
            stClientRecord += Client.Email() + Seperator;
            stClientRecord += Client.GetPhone() + Seperator;
            stClientRecord += Client.AccountNumber() + Seperator;
            stClientRecord += Client.PinCode + Seperator;
            stClientRecord += to_string(Client.AccountBalance);

            return stClientRecord;

        }

        void _AddDataLineToFile(string  stDataLine)
        {
            fstream MyFile;
            MyFile.open("Clients.txt", ios::out | ios::app);

            if (MyFile.is_open())
            {

                MyFile << stDataLine << endl;

                MyFile.close();
            }

        }

        static  vector <clsBankClient> _LoadClientsDataFromFile()
        {

            vector <clsBankClient> vClients;

            fstream MyFile;
            MyFile.open("Clients.txt", ios::in); 

            if (MyFile.is_open())
            {

                string Line;


                while (getline(MyFile, Line))
                {

                    clsBankClient Client = _ConvertLinetoClientObject(Line);

                    vClients.push_back(Client);
                }

                MyFile.close();

            }

            return vClients;

        }

            static void _SaveCleintsDataToFile(vector <clsBankClient> vClients)
            {

                fstream MyFile;
                MyFile.open("Clients.txt", ios::out);

                string DataLine;

                if (MyFile.is_open())
                {

                    for (clsBankClient C : vClients)
                    {
                        DataLine = _ConverClientObjectToLine(C);
                        MyFile << DataLine << endl;

                    }

                    MyFile.close();

                }

            }

            void _Update()
            {
                vector <clsBankClient> _vClients;
                _vClients = _LoadClientsDataFromFile();

                for (clsBankClient& C : _vClients)
                {
                    if (C.AccountNumber() == AccountNumber())
                    {
                        C = *this;
                        break;
                    }

                }

                _SaveCleintsDataToFile(_vClients);

            }

            void _AddNew()
            {
                _AddDataLineToFile(_ConverClientObjectToLine(*this));
            }

            string _PrepareTransferRegisterRecord(int Amount, clsBankClient DestinationClient, string UserName, string Seperator = "#//#")
            {
                string TransferLogRecord = "";
                TransferLogRecord += clsDate::GetSystemDateTimeString() + Seperator;
                TransferLogRecord += AccountNumber() + Seperator;
                TransferLogRecord += DestinationClient.AccountNumber() + Seperator;
                TransferLogRecord += to_string(Amount) + Seperator;
                TransferLogRecord += to_string(AccountBalance) + Seperator;
                TransferLogRecord += to_string(DestinationClient.AccountBalance) + Seperator;
                TransferLogRecord += UserName;

                return TransferLogRecord;
            }
    

            void _TransferRegister(int Amount, clsBankClient DestinationClient, string UserName)
            {
               string TRANSFER = _PrepareTransferRegisterRecord(Amount,DestinationClient,UserName);

                fstream MyFile;
                MyFile.open("TransferRegister.txt", ios::out | ios::app);

                if (MyFile.is_open())
                {
                    MyFile << TRANSFER << endl;
                    MyFile.close();
                }

            }

    public:

        struct stTransferLog
        {
            string DateTime;
            string SourceAccountNumber;
            string DestinationAccountNumber;
            int Amount;
            string SourceBalance;
            string DestinationBalance;
            string UserName;
        };


        clsBankClient(enMode Mode, string FirstName, string LastName,
            string Email, string Phone, string AccountNumber, string PinCode,
            float AccountBalance) : clsPerson(FirstName, LastName, Email, Phone)

        {
            _Mode = Mode;
            _AccountNumber = AccountNumber;
            _PinCode = PinCode;
            _AccountBalance = AccountBalance;

        }

        string AccountNumber()
        {
            return _AccountNumber;
        }

        void SetPinCode(string PinCode)
        {
            _PinCode = PinCode;
        }

        string &GetPinCode()
        {
            return _PinCode;
        }

        __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

        void SetAccountBalance(double AccountBalance)
        {
            _AccountBalance = AccountBalance;
        }

        int &GetAccountBalance()
        {
            return _AccountBalance;
        }

        __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) int AccountBalance;

        void Print()
        {
            cout << "\nClient Card:";
            cout << "\n___________________";
            cout << "\nFirstName   : " << GetFirstName();
            cout << "\nLastName    : " << GetLastName();
            cout << "\nFull Name   : " << FullName();
            cout << "\nEmail       : " << Email();
            cout << "\nPhone       : " << GetPhone();
            cout << "\nAcc. Number : " << _AccountNumber;
            cout << "\nPassword    : " << _PinCode;
            cout << "\nBalance     : " << _AccountBalance;
            cout << "\n___________________\n";

        }

        static clsBankClient Find(string AccountNumber)
        {


            fstream MyFile;
            MyFile.open("Clients.txt", ios::in); 

            if (MyFile.is_open())
            {
                string Line;
                while (getline(MyFile, Line))
                {
                    clsBankClient Client = _ConvertLinetoClientObject(Line);
                    if (Client.AccountNumber() == AccountNumber)
                    {
                        MyFile.close();
                        return Client;
                    }

                }

                MyFile.close();

            }

            return _GetEmptyClientObject();
        }

        static clsBankClient Find(string AccountNumber, string PinCode)
        {



            fstream MyFile;
            MyFile.open("Clients.txt", ios::in); 

            if (MyFile.is_open())
            {
                string Line;
                while (getline(MyFile, Line))
                {
                    clsBankClient Client = _ConvertLinetoClientObject(Line);
                    if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
                    {
                        MyFile.close();
                        return Client;
                    }

                }

                MyFile.close();

            }
            return _GetEmptyClientObject();
        }

        bool IsEmpty()
        {
            return (_Mode == enMode::EmptyMode);
        }

        static bool IsClientExist(string AccountNumber)
        {

            clsBankClient Client1 = clsBankClient::Find(AccountNumber);

            return (!Client1.IsEmpty());
        }

        enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1 , svFaildAccountNumberExists = 2
        };

        enSaveResults Save()
        {

            switch (_Mode)
            {
            case enMode::EmptyMode:
            {

                return enSaveResults::svFaildEmptyObject;
            }

            case enMode::UpdateMode:
            {


                _Update();

                return enSaveResults::svSucceeded;

                break;
            }
            case enMode::AddNewMode:
            {
                if (clsBankClient::IsClientExist(_AccountNumber))
                {
                    return enSaveResults::svFaildAccountNumberExists;
                }
                else
                {
                    _AddNew();

                    _Mode = enMode::UpdateMode;
                    return enSaveResults::svSucceeded;
                }

                break;
            }
            }

        }

        static clsBankClient GetAddNewClient(string AccountNumber)
        {
            return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "",0);
        }

        bool Delete()
        {
                vector <clsBankClient> _vClients;
                _vClients = _LoadClientsDataFromFile();

                for (clsBankClient& C : _vClients)
                {
                    if (C.AccountNumber() == _AccountNumber)
                    {
                        C._MarkedForDelete = true;
                        break;
                    }

                }

                _SaveCleintsDataToFile(_vClients);

                *this = _GetEmptyClientObject();

                return true;

            }


        static vector <clsBankClient> GetClientsList()
        {
            return  _LoadClientsDataFromFile();
        }

        static float GetTotalBalances()
        {
            vector <clsBankClient> vClients = clsBankClient::GetClientsList();

            double TotalBalances = 0;

            for (clsBankClient Client : vClients)
            {

                TotalBalances += Client.AccountBalance;
            }

            return TotalBalances;

        }

        void Deposit(int Amount)
        {
            _AccountBalance += Amount;
            Save();
        }

        bool Withdraw(int Amount)
        {
            if (Amount > _AccountBalance)
            {
                return false;
            }
            else
            {
                _AccountBalance -= Amount;
                Save();
                return true;
            }

        }

        bool Transfer(int Amount, clsBankClient& DestintaionClient)
        {
            if (Amount > _AccountBalance)
            {
                return false;
            }

            Withdraw(Amount);
            DestintaionClient.Deposit(Amount);
            _TransferRegister(Amount,DestintaionClient,CurrentUser.UserName);

            return true;

        }

        static stTransferLog _ConvertTransferRegisterLineToRecord(string Line, string Seperator = "#//#")
        {
            stTransferLog TransferLog;

            vector <string> TransferRegisterDataLine = ClsString::Split(Line, Seperator);
            TransferLog.DateTime = TransferRegisterDataLine[0];
            TransferLog.SourceAccountNumber = TransferRegisterDataLine[1];
            TransferLog.DestinationAccountNumber = TransferRegisterDataLine[2];
            TransferLog.Amount = stoi(TransferRegisterDataLine[3]);
            TransferLog.SourceBalance = TransferRegisterDataLine[4];
            TransferLog.DestinationBalance = TransferRegisterDataLine[5];
            TransferLog.UserName = TransferRegisterDataLine[6];

            return TransferLog;

        }

        static  vector <stTransferLog> GetTransferLog()
        {
            vector <stTransferLog> vTransferLog;

            fstream MyFile;
            MyFile.open("TransferRegister.txt", ios::in);

            if (MyFile.is_open())
            {

                string Line;

                stTransferLog TransferLog;

                while (getline(MyFile, Line))
                {

                   TransferLog = _ConvertTransferRegisterLineToRecord(Line);

                    vTransferLog.push_back(TransferLog);

                }

                MyFile.close();

            }

            return vTransferLog;

        }


    };
