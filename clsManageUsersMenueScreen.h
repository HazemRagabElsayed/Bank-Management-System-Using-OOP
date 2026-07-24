#pragma once

#include "clsScreen.h"
#include "clsListUsersScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"

class clsManageUsersMenueScreen:protected clsScreen
{
private:
	static void _ShowListUsersScreen() {
		//cout << "List Users Screen Will be here";
		clsListUsersScreen::ShowListUsersScreen();
	}
	static void _ShowAddNewUserScreen() {
		//cout << "Add New User Screen Will be here";
		clsAddNewUserScreen::ShowAddNewUserScreen();
	}
	static void _ShowDeleteUserScreen() {
		//cout << "Delete User Screen Will be here";
		clsDeleteUserScreen::ShowDeleteUserScreen();

	}
	static void _ShowUpdateUserScreen() {
		//cout << "Update User Screen Will be here";
		clsUpdateUserScreen::ShowUpdateUserScreen();
	}
	static void _ShowFindUserScreen() {
		//cout << "Find User Screen Will be here";
		clsFindUserScreen::ShowFindUserScreen();
	}

	static void _GoBackToManageUsersMenue() {

		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineAndEraseBuffer();
		cout << "\t    Press any key to go back to manage users menue";
		system("pause > 0");
		system("cls");
		ShowManageUsersMenueScreen();
	}

	enum enManageUsersMenueOption {
		enListUsers = 1,
		enAddNewUser = 2,
		enDeleteUser = 3,
		enUpdateUser = 4,
		enFindUser = 5,
		enMainMenue = 6

	};

	static enManageUsersMenueOption _ReadManageUsersMenueOption() {

		short ManageUsersMenueOption =
			clsInputValidate::ReadNumberBetween<short>(1, 6,
				"\t\t\t\tWrong Choice, Choose what do you want to do? [1 to 6]? ");
		return enManageUsersMenueOption(ManageUsersMenueOption);

	}

	static void _PerformManageUsersMenueOption(enManageUsersMenueOption ManageUsersMenueOption) {

		switch (ManageUsersMenueOption) {
		case enListUsers:
			system("cls");
			_ShowListUsersScreen();
			_GoBackToManageUsersMenue();
			break;
		case enAddNewUser:
			system("cls");
			_ShowAddNewUserScreen();
			_GoBackToManageUsersMenue();
			break;
		case enDeleteUser:
			system("cls");
			_ShowDeleteUserScreen();
			_GoBackToManageUsersMenue();
			break;
		case enUpdateUser:
			system("cls");
			_ShowUpdateUserScreen();
			_GoBackToManageUsersMenue();
			break;
		case enFindUser:
			system("cls");
			_ShowFindUserScreen();
			_GoBackToManageUsersMenue();
			break;
		case enMainMenue:

			break;
		}

	}

public:
	static void ShowManageUsersMenueScreen() {

		if (!_CheckAccessRights(clsUser::enPermissions::ManageUsers)) {
			return;
		}

		clsScreen::_DrawHeader("\t\t\t\t\t\tManage Users Screen");
		clsScreen::_DrawMenueHeader("\t\t\t\t\t\tManage Users Menue");
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[1] Show User List.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[2] Add New User.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[3] Delete User.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[4] Update User.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[5] Find User.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[6] Main Menue.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t      =================================================";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\tChoose what do you want to do? [1 to 6]? ";
		_PerformManageUsersMenueOption(_ReadManageUsersMenueOption());


	}


};

