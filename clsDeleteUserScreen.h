#pragma once

#include "clsScreen.h"

class clsDeleteUserScreen:protected clsScreen
{
private:

	static string _ReadUserName() {

		cout << "Please enter User Name: ";
		string UserName = clsInputValidate::ReadString();

		while (!clsUser::IsUserExist(UserName)) {

			clsUtil::NewLineWithoutErasingBuffer();
			cout << "User Name [" << UserName <<
				"] is not found, choose another one: ";
			UserName = clsInputValidate::ReadString();

		}

		return UserName;

	}


	static void _PrintUserCard(clsUser& User) {

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "User Card:";
		clsUtil::NewLineWithoutErasingBuffer();

		cout << "____________________________";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "First Name    :" << User.FirstName;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Last Name     :" << User.LastName;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Full Name     :" << User.FullName();
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Email         :" << User.Email;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Phone         :" << User.Phone;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "User Name     :" << User.UserName();
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Password      :" << User.Password;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Permissions   :" << User.Permissions;

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "____________________________";

	}
public:
	static void ShowDeleteUserScreen() {

		_DrawHeader("\t\t\t\t\t    Delete User Screen");

		string UserName = _ReadUserName();
		clsUtil::NewLineWithoutErasingBuffer();

		clsUser User = clsUser::Find(UserName);

		_PrintUserCard(User);

		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();

		cout << "Are you sure you want to delete this user y/n? ";
		char Answer;
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			if (User.Delete()) {

				clsUtil::NewLineWithoutErasingBuffer();
				cout << "User Deleted Successfully :-)";
				clsUtil::NewLineWithoutErasingBuffer();
				clsUtil::NewLineWithoutErasingBuffer();
				_PrintUserCard(User);

			}
			else
			{

			}
		}
		else {

		}


	}
};

