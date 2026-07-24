#pragma once

#include "clsScreen.h"

class clsFindClientScreen : protected clsScreen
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


	static void _PrintClientCard(clsBankClient& Client) {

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
		cout << "Balance       :" << Client.AccountBalance;

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "____________________________";

	}

public:
	static void ShowFindClientScreen() {

		if (!_CheckAccessRights(clsUser::enPermissions::FindClient)) {
			return;
		}

		_DrawHeader("\t\t\t\t\t   Find Client Screen");

		string AccountNumber = _ReadAccountNumber();

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		if (!Client.IsEmpty()) {
			clsUtil::NewLineWithoutErasingBuffer();
			cout << "Client Found :-)";
		}
		else
		{
			clsUtil::NewLineWithoutErasingBuffer();
			cout << "Client Not Found :-)";
		}

		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();

		_PrintClientCard(Client);

	}
};

