#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsString.h"
#include "clsPerson.h"
#include "clsDate.h"

using namespace std;

class clsBankClient : public clsPerson
{
private:

	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };

	enMode _Mode;
	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
	bool _MarkedForDelete = false;

	static clsBankClient _ConvertLineToClientObject(string Line, string Separator = "#//#") {

		vector<string> vClientDate = clsString::Split(Line, Separator);

		return clsBankClient(enMode::UpdateMode, vClientDate[0], vClientDate[1], vClientDate[2],
			vClientDate[3], vClientDate[4], vClientDate[5], stod(vClientDate[6]));

	}

	struct stTransferLogRecord;
	static  stTransferLogRecord _ConvertLineToTransferLogRecord(string Line, string Separator = "#//#") {

		vector<string> vTransferLogRecord = clsString::Split(Line, Separator);

		stTransferLogRecord TransferLogRecord;

		TransferLogRecord.DateTime = vTransferLogRecord[0];
		TransferLogRecord.SourceAccountNumber = vTransferLogRecord[1];
		TransferLogRecord.DestinationAccountNumber = vTransferLogRecord[2];
		TransferLogRecord.TransferAmount =         stod(vTransferLogRecord[3]);
		TransferLogRecord.SourceBalanceAfter =      stod(vTransferLogRecord[4]);
		TransferLogRecord.DestinationBalanceAfter = stod(vTransferLogRecord[5]);
		TransferLogRecord.UserName = vTransferLogRecord[6];

		return TransferLogRecord;
	}

	static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
	{

		string stClientRecord = "";
		stClientRecord += Client.FirstName + Seperator;
		stClientRecord += Client.LastName + Seperator;
		stClientRecord += Client.Email + Seperator;
		stClientRecord += Client.Phone + Seperator;
		stClientRecord += Client.AccountNumber() + Seperator;
		stClientRecord += Client.PinCode + Seperator;
		stClientRecord += to_string(Client.AccountBalance);

		return stClientRecord;

	}

	string _PrepareTransferRecord(float TransferAmount, clsBankClient DestinationClient,string UserName ,string Seperator = "#//#")
	{

		string stTransferRecord = "";
		stTransferRecord += clsDate::GetSystemDateTimeString() + Seperator;
		stTransferRecord += _AccountNumber + Seperator;
		stTransferRecord += DestinationClient.AccountNumber() + Seperator;
		stTransferRecord += to_string(TransferAmount) + Seperator;
		stTransferRecord += to_string(_AccountBalance) + Seperator;
		stTransferRecord += to_string(DestinationClient.AccountBalance) + Seperator;
		stTransferRecord += UserName;

		return stTransferRecord;

	}

	static  vector <clsBankClient> _LoadClientsDataFromFile()
    {

        vector <clsBankClient> vClients;

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {

            string Line;


            while (getline(MyFile, Line))
            {

                clsBankClient Client = _ConvertLineToClientObject(Line);

                vClients.push_back(Client);
            }

            MyFile.close();

        }

        return vClients;

    }

	static void _SaveClientsDataToFile(vector <clsBankClient> vClients)
    {

        fstream MyFile;
        MyFile.open("Clients.txt", ios::out);//overwrite

        string DataLine;

        if (MyFile.is_open())
        {

            for (clsBankClient & C : vClients)
            {
				if (C.MarkedForDeleted() == false) {
					DataLine = _ConverClientObjectToLine(C);
					MyFile << DataLine << endl;
				}
                

            }

            MyFile.close();

        }

    }

	void _Update() {

		vector <clsBankClient> Clients = _LoadClientsDataFromFile();


			for(clsBankClient & C: Clients)
			if (C._AccountNumber == AccountNumber()) {
				C = *this;
				break;

			}

			_SaveClientsDataToFile(Clients);

	}

	void _AddNew()
	{

		_AddDataLineToFile(_ConverClientObjectToLine(*this));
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

	void _RegisterTransfer(string  TransferDateLine)
	{

		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << TransferDateLine << endl;

			MyFile.close();
		}

	}

	static clsBankClient _GetEmptyClientObject() {
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}


public:

	struct stTransferLogRecord {
	
		string DateTime;
		string SourceAccountNumber;
		string DestinationAccountNumber;
		float TransferAmount;
		float SourceBalanceAfter;
		float DestinationBalanceAfter;
		string UserName;
	
	};

	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, 
		string AccountNumber, string PinCode, float AccountBalance
		) :
		clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
	}

	bool IsEmpty() {
		return (EmptyMode == _Mode);
	}

	bool MarkedForDeleted()
	{
		return _MarkedForDelete;
	}

	string AccountNumber() {
		return _AccountNumber;
	}

	string GetPinCode() {
		return _PinCode;
	}
	void SetPinCode(string PinCode) {
		_PinCode = PinCode;
	}

	__declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

	float GetAccountBalance() {
		return _AccountBalance;
	}
	void SetAccountBalance(float AccountBalance) {
		_AccountBalance = AccountBalance;
	}

	/* 
      No UI Related code iside object.
    void Print()
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << FirstName;
        cout << "\nLastName    : " << LastName;
        cout << "\nFull Name   : " << FullName();
        cout << "\nEmail       : " << Email;
        cout << "\nPhone       : " << Phone;
        cout << "\nAcc. Number : " << _AccountNumber;
        cout << "\nPassword    : " << _PinCode;
        cout << "\nBalance     : " << _AccountBalance;
        cout << "\n___________________\n";

    }*/

	__declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

	static clsBankClient Find(string AccountNumber) {

		fstream MyFile;
		

		MyFile.open("Clients.txt", ios::in);

			string Line;
			if (MyFile.is_open()) {

				while (getline(MyFile, Line)) {

					clsBankClient Client = _ConvertLineToClientObject(Line);
					if (Client._AccountNumber == AccountNumber) {

						MyFile.close();
						return Client;

					}

				}
				MyFile.close();
			}

			return _GetEmptyClientObject();

	}

	static clsBankClient Find(string AccountNumber, string PinCode) {

		fstream MyFile;


		MyFile.open("Clients.txt", ios::in);

		string Line;

		if (MyFile.is_open()) {
			while (getline(MyFile, Line)) {

				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client._AccountNumber == AccountNumber && Client._PinCode == PinCode) {

					MyFile.close();
					return Client;

				}

			}
			MyFile.close();
		}

		return _GetEmptyClientObject();

	}

	enum enSaveResults { svFailedEmptyObject = 0, svSucceeded = 1 , svFailedAccountNumberExists = 2};

	enSaveResults Save()
	{

		switch (_Mode)
		{
		case enMode::EmptyMode:
		{
			if (IsEmpty())
			{

				return enSaveResults::svFailedEmptyObject;

			}

		}

		case enMode::UpdateMode:
		{


			_Update();

			return enSaveResults::svSucceeded;

			break;
		}

		case enMode::AddNewMode:
		{
			//This will add new record to file or database
			if (clsBankClient::IsClientExist(_AccountNumber))
			{
				return enSaveResults::svFailedAccountNumberExists;
			}
			else
			{
				_AddNew();

				//We need to set the mode to update after add new
				_Mode = enMode::UpdateMode;
				return enSaveResults::svSucceeded;
			}

			break;
		}
		}

	}

	static bool IsClientExist(string AccountNumber) {

		clsBankClient Client = Find(AccountNumber);

		return (!Client.IsEmpty());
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
				_SaveClientsDataToFile(_vClients);
				*this = _GetEmptyClientObject();
				return true;
			}

		}



		return false;

	}

	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}

	static vector <clsBankClient> GetClientsList() {
		return _LoadClientsDataFromFile();
	}

	static vector <stTransferLogRecord> GetTransfersLogList() {

		vector <stTransferLogRecord> vTransferLogRecords;

		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;


			while (getline(MyFile, Line))
			{

				stTransferLogRecord TransferLogRecord = _ConvertLineToTransferLogRecord(Line);

				vTransferLogRecords.push_back(TransferLogRecord);
			}

			MyFile.close();

		}

		return vTransferLogRecords;
	}

	void Deposit(double Amount)
	{
		_AccountBalance += Amount;
		Save();
	}

	bool Withdraw(double Amount)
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

	static double GetTotalBalances()
	{
		vector <clsBankClient> vClients = clsBankClient::GetClientsList();

		double TotalBalances = 0;

		for (clsBankClient Client : vClients)
		{

			TotalBalances += Client.AccountBalance;
		}

		return TotalBalances;

	}

	bool Transfer(float Amount, clsBankClient& DestinationClient, string UserName)
	{
		if (Amount > AccountBalance)
		{
			return false;
		}

		Withdraw(Amount);
		DestinationClient.Deposit(Amount);
		_RegisterTransfer(_PrepareTransferRecord(Amount, DestinationClient, UserName));

		return true;
	}


};

