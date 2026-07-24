#pragma once

#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsListClientsScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsMenueScreen.h"
#include "clsManageUsersMenueScreen.h"

class clsShowMainMenueScreen : protected clsScreen
{

private:
	static void _ShowListClientsScreen() {
		//cout << "List Clients Screen Will be here";
		clsListClientsScreen::ShowListClientsScreen();
	}
	static void _ShowAddNewClientScreen() {
		//cout << "Add New Client Screen Will be here";
		clsAddNewClientScreen::ShowAddNewClientScreen();
	}
	static void _ShowDeleteClientScreen() {
		//cout << "Delete Client Screen Will be here";
		clsDeleteClientScreen::ShowDeleteClientScreen();

	}
	static void _ShowUpdateClientScreen() {
		//cout << "Update Client Screen Will be here";
		clsUpdateClientScreen::ShowUpdateClientScreen();
	}
	static void _ShowFindClientScreen() {
		//cout << "Find Client Screen Will be here";
		clsFindClientScreen::ShowFindClientScreen();
	}
	static void _ShowTransactionsMenueScreen() {
		//cout << "Transactoins Menue Screen Will be here";
		clsTransactionsMenueScreen::ShowTransactionsMenueScreen();
	}
	static void _ShowManageUsersMenueScreen() {
		//cout << "Manage Users Menue Screen Will be here";
		clsManageUsersMenueScreen::ShowManageUsersMenueScreen();
	}

	static void _GoBackToMainMenue() {

		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineAndEraseBuffer();
		cout << "\t    Press any key to go back to main menue";
		system("pause > 0");
		system("cls");
		ShowMainMenueScreen();
	}

	static void _Logout() {
		CurrentUser = clsUser::Find("", "");
	}

	enum enMainMenueOption {
		enListClients = 1,
		enAddNewClient = 2,
		enDeleteClient = 3,
		enUpdateClient = 4,
		enFindClient = 5,
		enTransactoinsMenue = 6,
		enManageUsersMenue = 7,
		enLogout = 8

	};

	static enMainMenueOption _ReadMainMenueOption() {

		short MainMenueOption = 
			clsInputValidate::ReadNumberBetween<short>(1,8,
				"\t\t\t\tWrong Choice, Choose what do you want to do? [1 to 8]? ");
		return enMainMenueOption(MainMenueOption);

	}

	static void _PerformMainMenueOption(enMainMenueOption MainMenueOption) {

		switch (MainMenueOption) {
		case enListClients:
			system("cls");
			_ShowListClientsScreen();
			_GoBackToMainMenue();
			break;
		case enAddNewClient:
			system("cls");
			_ShowAddNewClientScreen();
			_GoBackToMainMenue();
			break;
		case enDeleteClient:
			system("cls");
			_ShowDeleteClientScreen();
			_GoBackToMainMenue();
			break;
		case enUpdateClient:
			system("cls");
			_ShowUpdateClientScreen();
			_GoBackToMainMenue();
			break;
		case enFindClient:
			system("cls");
			_ShowFindClientScreen();
			_GoBackToMainMenue();
			break;
		case enTransactoinsMenue:
			system("cls");
			_ShowTransactionsMenueScreen();
			_GoBackToMainMenue();
			break;
		case enManageUsersMenue:
			system("cls");
			_ShowManageUsersMenueScreen();
			_GoBackToMainMenue();
			break;
		case enLogout:
			system("cls");
			_Logout();
			break;
		}

	}

public:
	static void ShowMainMenueScreen() {

		clsScreen::_DrawHeader("\t\t\t\t\t\tMain Screen");
		clsScreen::_DrawMenueHeader("\t\t\t\t\t\tMain Menue");
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[1] Show Client List.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[2] Add New Client.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[3] Delete Client.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[4] Update Client.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[5] Find Client.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[6] Transactons.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[7] Manage Users.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[8] Logout.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t      =================================================";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\tChoose what do you want to do? [1 to 8]? ";
		_PerformMainMenueOption(_ReadMainMenueOption());


	}



};

