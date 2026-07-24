#pragma once

#include "clsPerson.h"
#include "clsString.h"
#include <string>
#include <vector>
#include <fstream>

class clsBankClient : public clsPerson
{
private:

	enum EnMode { EmptyMode = 1, UpdateMode = 2, AddNewMode = 3 };
	EnMode _Mode;
	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
	bool _MarkedForDelete = false;

	static string _ConvertClientObjectToLine(clsBankClient Client, string Separator = "#//#") {

		string ClientLine = "";

		ClientLine += Client.FirstName + Separator;
		ClientLine += Client.LastName + Separator;
		ClientLine += Client.Email + Separator;
		ClientLine += Client.Phone + Separator;
		ClientLine += Client.AccountNumber() + Separator;
		ClientLine += Client.PinCode + Separator;
		ClientLine += to_string(Client.AccountBalance);

		return ClientLine;

	}
	static clsBankClient _ConvertLinetoClientObject(string Line, string Separator = "#//#") {

		vector <string> vClientDate = clsString::Split(Line, Separator);

		return clsBankClient(EnMode::UpdateMode, vClientDate[0], vClientDate[1], vClientDate[2],
			vClientDate[3], vClientDate[4], vClientDate[5], stof(vClientDate[6]));
	}

	static vector <clsBankClient> _LoadClientsDataFromFile() {

		vector <clsBankClient> vClients;

		fstream MyFile;

		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open()) {

			string Line;
			while (getline(MyFile, Line)) {

				clsBankClient Client = _ConvertLinetoClientObject(Line);
				vClients.push_back(Client);
			}

			MyFile.close();
		}

		return vClients;
	}
	static void _SaveClientsDateToFile(vector <clsBankClient>& vClients) {

		fstream MyFile;

		MyFile.open("Clients.txt", ios::out);
		if (MyFile.is_open()) {

			for (clsBankClient& Client : vClients) {

				if (!Client.MarkedForDelete()) {

					string ClientLine = _ConvertClientObjectToLine(Client);
					MyFile << ClientLine << endl;

				}


			}

			MyFile.close();
		}

		
	}

	void _Update() {

		vector <clsBankClient> vClients = _LoadClientsDataFromFile();

		for (clsBankClient& Client : vClients) {
			if (Client.AccountNumber() == AccountNumber()) {
				Client = *this;
				break;
			}
		}

		_SaveClientsDateToFile(vClients);

	}

	//Need To Implement Again From Scratch
	void _AddNew() {

		_AddDateLineToFile(_ConvertClientObjectToLine(*this));

	}

	static void _AddDateLineToFile(string Line) {

		fstream MyFile;

		MyFile.open("Clients.txt", ios::out |ios::app);
		if (MyFile.is_open()) {

			MyFile << Line << endl;

			MyFile.close();
		}

	}

	static clsBankClient _GetEmptyClientObject() {
		return clsBankClient(EnMode::EmptyMode, "", "", "", "", "", "", 0);
	}

public:

	clsBankClient(EnMode Mode, string FirstName, string LastName, string Email, string Phone
		, string AccountNumber, string PinCode, double AccountBalance) : 
		clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
	}

	string AccountNumber() {
		return _AccountNumber;
	}

	void SetPinCode(string PinCode) {
		_PinCode = PinCode;
	}
	string GetPinCode() {
		return _PinCode;
	}
	__declspec(property(put = SetPinCode, get = GetPinCode)) string PinCode;

	void SetAccountBalance(float AccountBalance) {
		_AccountBalance = AccountBalance;
	}
	float GetAccountBalance() {
		return _AccountBalance;
	}
	__declspec(property(put = SetAccountBalance, get = GetAccountBalance)) float AccountBalance;

	bool MarkedForDelete() {
		return _MarkedForDelete;
	}

	bool IsEmpty() {

		return (EnMode::EmptyMode == _Mode);

	}

	static bool IsClientExist(string AccountNumber) {

		clsBankClient Client = Find(AccountNumber);
		return (!Client.IsEmpty());
	}

	static clsBankClient Find(string AccountNumber) {

		fstream MyFile;

		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open()) {

			string Line;
			while (getline(MyFile, Line)) {

				clsBankClient Client = _ConvertLinetoClientObject(Line);
				if (Client.AccountNumber() == AccountNumber) {

					MyFile.close();
					return Client;

				}
			}

			MyFile.close();
			return _GetEmptyClientObject();
		}
	}
	static clsBankClient Find(string AccountNumber, string PinCode) {

		fstream MyFile;

		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open()) {

			string Line;
			while (getline(MyFile, Line)) {

				clsBankClient Client = _ConvertLinetoClientObject(Line);

				if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode) {

					MyFile.close();
					return Client;

				}

			}

			MyFile.close();
			return _GetEmptyClientObject();
		}
	}

	static clsBankClient GetAddNewClientObject(string AccountNumber) {
		return clsBankClient(EnMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}

	enum EnSaveResults { enSvSuccedded = 0, enSvFailedEmptyObject = 1, enSvFailedAccountNumberExists = 2};

	EnSaveResults Save() {

		switch (_Mode) {
		case EnMode::EmptyMode:

			return EnSaveResults::enSvFailedEmptyObject;
			break;

		case EnMode::UpdateMode:
			
			_Update();
			return EnSaveResults::enSvSuccedded;
			break;

		case EnMode::AddNewMode:

			if (clsBankClient::IsClientExist(_AccountNumber)) {

				return EnSaveResults::enSvFailedAccountNumberExists;

			}
			else {

				_AddNew();
				_Mode = EnMode::UpdateMode;
				return EnSaveResults::enSvSuccedded;
			}
	
		}
	}

	//Need To Implement Again From Scratch
	bool Delete() {

		vector <clsBankClient> vClients = _LoadClientsDataFromFile();

		for (clsBankClient& Client : vClients) {
			if (Client.AccountNumber() == AccountNumber()) {

				Client._MarkedForDelete = true;
				_SaveClientsDateToFile(vClients);
				*this = _GetEmptyClientObject();
				return true;
			}
		}

		return false;

	}

	static vector <clsBankClient> GetClientsList() {
		return _LoadClientsDataFromFile();
	}

	bool Deposit(float Amount) {

		AccountBalance += Amount;
		switch (Save()) {
		case EnSaveResults::enSvSuccedded:
			return true;
		default:
			return false;
		}

	}

	bool Withdraw(float Amount) {

		if (Amount > AccountBalance) {
			return false;
		}

		AccountBalance -= Amount;
		Save();
		return true;

	}

	static float GetTotalBalances() {
		vector <clsBankClient> Clients = GetClientsList();
		float TotalBalances = 0;

		for (clsBankClient& Client : Clients) {
			TotalBalances += Client.AccountBalance;
		}

		return TotalBalances;

	}

	bool Transfer(float Amount, clsBankClient& DestClient) {

		if (Withdraw(Amount)) {

			DestClient.Deposit(Amount);
			return true;
		}
		return false;

	}

};

