#pragma once

#include "clsScreen.h"

class clsTotalBalancesScreen : protected clsScreen
{
private:

	static void _PrintClientRecord(clsBankClient& Client) {

		cout << left << setw(20) << "" << setw(30) << "| " + Client.AccountNumber()
			<< setw(40) << "| " + Client.FullName();
		cout << "| " << setw(20) << left << Client.AccountBalance;

	}

public:
	static void ShowTotalBalancesScreen() {

		vector <clsBankClient> Clients = clsBankClient::GetClientsList();
		float TotalBalances = clsBankClient::GetTotalBalances();

		_DrawHeader("\t\t\t\t\t\tBalances List Screen",
			"\t\t\t\t\t\t(" + to_string(Clients.size()) + ")" + "  Client(s).");

		cout << left << setw(12) << "" << "_________________________________________________________________________________________________";
		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();
		cout << left << setw(20) << "" << setw(30) << "| Account Number"
			<< setw(40) << "| Client Name"
			<< setw(20) << "| Balance";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << left << setw(12) << "" << "_________________________________________________________________________________________________";
		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();

		if (Clients.size() != 0) {

			for (clsBankClient& Client : Clients) {

				_PrintClientRecord(Client);
				clsUtil::NewLineWithoutErasingBuffer();

			}

		}
		else {
			cout << "No Data is available";
		}

		

		cout << left << setw(12) << "" << "_________________________________________________________________________________________________";
		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();
		cout << left << setw(80) << "" << "Total Balances = " << TotalBalances;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << left << setw(50) << "" << "( " << clsUtil::NumberToText(TotalBalances) << " )";

	}
};

