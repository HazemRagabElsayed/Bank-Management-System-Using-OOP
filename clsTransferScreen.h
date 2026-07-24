#pragma once

#include "clsScreen.h"

class clsTransferScreen:protected clsScreen
{
private:

	static string _ReadAccountNumber(string Message) {

		cout << Message;
		string AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber)) {

			clsUtil::NewLineWithoutErasingBuffer();
			cout << "Account Number [" << AccountNumber <<
				"] is not found, choose another one: ";
			cout << Message;
			AccountNumber = clsInputValidate::ReadString();


		}

		return AccountNumber;

	}

	static void _PrintClientCard(clsBankClient& Client) {

		cout << "Client Card:";
		clsUtil::NewLineWithoutErasingBuffer();

		cout << "____________________________";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Full Name     :" << Client.FullName();
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Acc. Number   :" << Client.AccountNumber();
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Balance       :" << Client.AccountBalance;

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "____________________________";

	}

	static float _ReadTransAmount(clsBankClient &SrcClient) {


		cout << "Enter Transfer Amount? ";
		float TransAmount = clsInputValidate::ReadNumber<float>();

		while (TransAmount > SrcClient.AccountBalance) {
			clsUtil::NewLineWithoutErasingBuffer();
			cout << "Amount Exceeds the available Balance, Enter another Amount ? ";
			TransAmount = clsInputValidate::ReadNumber<float>();
		}

		return TransAmount;

	}

public:
	static void ShowTransferScreen() {

		_DrawHeader("\t\t\t\t\t\tTransfer Screen");

		clsBankClient SrcClient = clsBankClient::
			Find(_ReadAccountNumber("Please enter AccountNumber to Transfer From: "));

		clsUtil::NewLineWithoutErasingBuffer();

		_PrintClientCard(SrcClient);

		clsUtil::NewLineWithoutErasingBuffer();

		clsBankClient DestClient =clsBankClient::
			Find(_ReadAccountNumber("Please enter AccountNumber to Transfer To: "));

		clsUtil::NewLineWithoutErasingBuffer();

		_PrintClientCard(DestClient);

		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();

		float TransAmount = _ReadTransAmount(SrcClient);

		clsUtil::NewLineWithoutErasingBuffer();

		cout << "Are you sure you want to perform this operation? y/n? ";

		char Answer;

		cin >> Answer;

		if (toupper(Answer) == 'Y') {

			if (SrcClient.Transfer(TransAmount, DestClient)) {
				clsUtil::NewLineWithoutErasingBuffer();
				cout << "Transfer  done Successfully";
				clsUtil::NewLineWithoutErasingBuffer();
			}

		}

		clsUtil::NewLineWithoutErasingBuffer();

		_PrintClientCard(SrcClient);

		clsUtil::NewLineWithoutErasingBuffer();

		clsUtil::NewLineWithoutErasingBuffer();

		_PrintClientCard(DestClient);

		clsUtil::NewLineWithoutErasingBuffer();


	}

};

