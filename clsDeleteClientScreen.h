#pragma once

#include "clsScreen.h"


class clsDeleteClientScreen:protected clsScreen
{
private:

	static string _ReadAccountNumber() {
		cout << "Please enter Account Number: ";
		string AccountNumber = clsInputValidate::ReadString();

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
	static void ShowDeleteClientScreen() {

		if (!_CheckAccessRights(clsUser::enPermissions::DeleteClient)) {
			return;
		}

		_DrawHeader("\t\t\t\t\t    Delete Client Screen");

		string AccountNumber = _ReadAccountNumber();
		clsUtil::NewLineWithoutErasingBuffer();

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		_PrintClientCard(Client);
		
		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();

		cout << "Are you sure you want to delete this client y/n? ";
		char Answer;
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			if (Client.Delete()) {

				clsUtil::NewLineWithoutErasingBuffer();
				cout << "Client Deleted Successfully :-)";
				clsUtil::NewLineWithoutErasingBuffer();
				clsUtil::NewLineWithoutErasingBuffer();
				_PrintClientCard(Client);

			}
			else
			{

			}
		}
		else {

		}
		

	}
};

