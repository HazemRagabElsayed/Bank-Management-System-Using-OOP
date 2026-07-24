#pragma once

#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"

class clsAddNewUserScreen:protected clsScreen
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

	static clsUser _ReadUserInfo() {

		string UserName = _ReadUserName();
		clsUtil::NewLineWithoutErasingBuffer();

		clsUser User = clsUser::GetAddNewUserObject(UserName);

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter First Name: ";
		User.FirstName = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter Last Name: ";
		User.LastName = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter Email: ";
		User.Email = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter Phone: ";
		User.Phone = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter Password: ";
		User.Password = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter Permissions: ";
		clsUtil::NewLineWithoutErasingBuffer();

		cout << "Do you want to give full access? y/n? ";
		char Answer;
		cin >> Answer;
		clsUtil::NewLineWithoutErasingBuffer();

		switch (toupper(Answer) ){
		case 'Y':
			User.Permissions = clsUser::enPermissions::All;
			return User;
		case 'N':
			User.Permissions = clsUser::enPermissions::None;
			break;
		default:
			User.Permissions = clsUser::enPermissions::None;
			break;
		}

		cout << "Do you want to give access to :";
		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();

		cout << "Show Client List? y/n?";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
			User.Permissions |= clsUser::enPermissions::ShowClientList;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Add New Client? y/n?";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
			User.Permissions |= clsUser::enPermissions::AddNewClient;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Delete Client? y/n?";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
			User.Permissions |= clsUser::enPermissions::DeleteClient;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Update Client? y/n?";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
			User.Permissions |= clsUser::enPermissions::UpdateClient;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Find Client? y/n?";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
			User.Permissions |= clsUser::enPermissions::FindClient;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Transactions? y/n?";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
			User.Permissions |= clsUser::enPermissions::Transactions;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Manage Users? y/n?";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
			User.Permissions |= clsUser::enPermissions::ManageUsers;
		clsUtil::NewLineWithoutErasingBuffer();

		return User;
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
	static void ShowAddNewUserScreen() {

		_DrawHeader("\t\t\t\t\t   Add New User Screen");

		clsUser User = _ReadUserInfo();

		clsUtil::NewLineWithoutErasingBuffer();

		switch (User.Save()) {

		case clsUser::enSaveResults::svSuccedded:
			cout << "User Added Successfully :-)";
			clsUtil::NewLineWithoutErasingBuffer();
			_PrintUserCard(User);
			break;
		case clsUser::enSaveResults::svFailedUserExists:
			cout << "Error : User Exists";
			break;
		case clsUser::enSaveResults::svFailedEmptyObject:
			cout << "Error : Empty Object";
			break;

		default:
			cout << "Unknown Error";
		}
	}
};

