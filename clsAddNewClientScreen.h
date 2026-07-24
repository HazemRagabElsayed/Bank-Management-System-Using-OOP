#pragma once

#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

class clsAddNewClientScreen:protected clsScreen
{
private:

	static string _ReadAccountNumber() {
		cout << "Please enter Account Number: ";
		string AccountNumber = clsInputValidate::ReadString();
		clsUtil::NewLineWithoutErasingBuffer();


		while (!clsBankClient::IsClientExist(AccountNumber)) {

			cout << "Account Number [" << AccountNumber <<
				"] is not found, choose another one: ";
			AccountNumber = clsInputValidate::ReadString();
			clsUtil::NewLineWithoutErasingBuffer();

		}

		return AccountNumber;

	}


	static clsBankClient _ReadClientInfo() {
		
		string AccountNumber = _ReadAccountNumber();

		clsBankClient Client = clsBankClient::GetAddNewClientObject(AccountNumber);

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter First Name: ";
		Client.FirstName = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter Last Name: ";
		Client.LastName = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter Email: ";
		Client.Email = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter Phone: ";
		Client.Phone = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter PinCode: ";
		Client.PinCode = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter Account Balance: ";
		Client.AccountBalance = clsInputValidate::ReadNumber<float>();

		return Client;
	}

	static void _PrintClientCard(clsBankClient& Client) {

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Client Card:";
		clsUtil::NewLineWithoutErasingBuffer();
		
		cout << "____________________________";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "First Name    :" << Client.FirstName;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Last Name     :" << Client.LastName;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Full Name     :" << Client.FullName();
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Email         :" << Client.Email;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Phone         :" << Client.Phone;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Acc. Number   :" << Client.AccountNumber();
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Password      :" << Client.PinCode;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Balance       :" <<Client.AccountBalance;

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "____________________________";

	}

public:
	static void ShowAddNewClientScreen() {

		if (!_CheckAccessRights(clsUser::enPermissions::AddNewClient)) {
			return;
		}

		_DrawHeader("\t\t\t\t\t   Add New Client Screen");

		clsBankClient Client = _ReadClientInfo();

		clsUtil::NewLineWithoutErasingBuffer();

		switch (Client.Save()) {

		case clsBankClient::EnSaveResults::enSvSuccedded:
			cout << "Account Added Successfully :-)";
			clsUtil::NewLineWithoutErasingBuffer();
			_PrintClientCard(Client);
			break;
		case clsBankClient::EnSaveResults::enSvFailedAccountNumberExists:
			cout << "Error : Account Number Exists";
			break;
		case clsBankClient::EnSaveResults::enSvFailedEmptyObject:
			cout << "Error : Empty Object";
			break;

		default:
			cout << "Unknown Error";
		}
	}
};

