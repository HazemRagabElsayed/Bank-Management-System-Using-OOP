#pragma once

#include "clsScreen.h"

class clsFindUserScreen:protected clsScreen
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
	static void ShowFindUserScreen() {

		_DrawHeader("\t\t\t\t\t   Find User Screen");

		string UserName = _ReadUserName();

		clsUser User = clsUser::Find(UserName);

		if (!User.IsEmpty()) {
			clsUtil::NewLineWithoutErasingBuffer();
			cout << "User Found :-)";
		}
		else
		{
			clsUtil::NewLineWithoutErasingBuffer();
			cout << "User Not Found :-)";
		}

		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();

		_PrintUserCard(User);

	}
};

