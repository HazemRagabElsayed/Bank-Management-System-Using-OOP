#pragma once

#include "clsScreen.h"

class clsDepositScreen : protected clsScreen
{
private:

	static string _ReadAccountNumber() {

		cout << "Please enter Account Number: ";
		string AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber)) {

			clsUtil::NewLineWithoutErasingBuffer();
			cout << "Client with [" << AccountNumber <<
				"] does not exist.";
			clsUtil::NewLineWithoutErasingBuffer();
			clsUtil::NewLineWithoutErasingBuffer();
			cout << "Please enter Account Number: ";
			AccountNumber = clsInputValidate::ReadString();

		}

		return AccountNumber;

	}

	static float _ReadDepositAmount() {

		cout << "please enter deposit amount?";

		clsUtil::NewLineWithoutErasingBuffer();

		float DepositAmount = clsInputValidate::ReadNumber<float>();

		return DepositAmount;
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
	static void ShowDepositScreen() {

		_DrawHeader("\t\t\t\t\t   Deposit Screen");

		clsUtil::NewLineWithoutErasingBuffer();


		string AccountNumber = _ReadAccountNumber();

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		clsUtil::NewLineWithoutErasingBuffer();

		_PrintClientCard(Client);

		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();

		float DepositAmount = _ReadDepositAmount();

		clsUtil::NewLineWithoutErasingBuffer();

		cout << "Are you sure you want to perform this transaction? y/n? ";

		char Answer;
		cin >> Answer;

		clsUtil::NewLineWithoutErasingBuffer();

		switch (tolower(Answer)) {

		case 'y':

			if (Client.Deposit(DepositAmount)) {

				cout << "Amount Deposited Successfully.";

				clsUtil::NewLineWithoutErasingBuffer();
				clsUtil::NewLineWithoutErasingBuffer();

				cout << "New Balance Is: " << Client.AccountBalance;

				

			}
			else {

				cout << "Error Deposit did not Succeed";

			}

			break;

		case 'n':

			cout << "Operation was cancelled";

			break;

		default:
			cout << "Error Invalid Answer";
			break;

		}

		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();

	}
};

