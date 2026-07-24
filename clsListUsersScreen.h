#pragma once

#include "clsScreen.h"
#include "clsUser.h"

class clsListUsersScreen:protected clsScreen
{
private:

	static void _PrintUserRecord(clsUser& User) {

		cout << left << setw(12) << "" << setw(10) << "| " + User.UserName()
			<< setw(16) << "| " + User.FullName()
			<< setw(14) << "| " + User.Phone
			<< setw(32) << "| " + User.Email
			<< setw(12) << "| " + User.Password;
		cout << "| " << setw(7) << left << User.Permissions;

	}

public:
	static void ShowListUsersScreen() {

		vector <clsUser> Users = clsUser::GetUsersList();

		_DrawHeader("\t\t\t\t\t\tUser List Screen",
			"\t\t\t\t\t\t(" + to_string(Users.size()) + ")" + "  User(s).");

		cout << left << setw(12) << "" << "_________________________________________________________________________________________________";
		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();
		cout << left << setw(12) << "" << setw(10) << "| UserName"
			<< setw(16) << "| Full Name"
			<< setw(14) << "| Phone"
			<< setw(32) << "| Email"
			<< setw(12) << "| Password"
			<< setw(7) << "| Permissions";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << left << setw(12) << "" << "_________________________________________________________________________________________________";
		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();
		for (clsUser& User : Users) {

			_PrintUserRecord(User);
			clsUtil::NewLineWithoutErasingBuffer();

		}

		cout << left << setw(12) << "" << "_________________________________________________________________________________________________";

	}
};

