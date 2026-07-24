#pragma once

#include "clsScreen.h"
#include "clsBankClient.h"
#include <iomanip>

class clsListClientsScreen:protected clsScreen
{

private:

	static void _PrintClientRecord(clsBankClient& Client) {

		cout << left << setw(12) << "" << setw(18) << "| " + Client.AccountNumber()
			<< setw(24) << "| " + Client.FullName()
			<< setw(12) << "| " + Client.Phone
			<< setw(21) << "| " + Client.Email
			<< setw(12) << "| " + Client.PinCode;
		    cout << "| " << setw(9) << left << Client.AccountBalance;

	} 
	 
public: 
	static void ShowListClientsScreen() {

		if (!_CheckAccessRights(clsUser::enPermissions::ShowClientList)) {
			return;
		}

		vector <clsBankClient> Clients = clsBankClient::GetClientsList();

		_DrawHeader("\t\t\t\t\t\tClient List Screen",
			"\t\t\t\t\t\t(" + to_string(Clients.size()) + ")" + "  Client(s).");

		cout << left << setw(12) << "" << "_________________________________________________________________________________________________";
		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();
		cout << left << setw(12) <<"" <<setw(18)<< "| Account Number"
			<< setw(24) << "| Client Name"
			<< setw(12) << "| Phone"
			<< setw(21) << "| Email"
			<< setw(12) << "| PinCode"
			<< setw(9) << "| Balance";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << left << setw(12) << "" << "_________________________________________________________________________________________________";
		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();
		for (clsBankClient& Client : Clients) {

			_PrintClientRecord(Client);
			clsUtil::NewLineWithoutErasingBuffer();

		}

		cout << left << setw(12) << "" << "_________________________________________________________________________________________________";

	}
};

