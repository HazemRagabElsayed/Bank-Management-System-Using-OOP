#pragma once

#include "clsScreen.h"


//Need to be implemented again
class clsLoginScreen:protected clsScreen
{
	
private:

	static void _Login() {

		string UserName;
		string Password;
		bool LoginFailed = false;

		do {

			if (LoginFailed) {

				clsUtil::NewLineWithoutErasingBuffer();
				cout << "Invalid User Name/Password!";
				clsUtil::NewLineWithoutErasingBuffer();
				clsUtil::NewLineWithoutErasingBuffer();

			}

			cout << "Enter User Name: ";
			UserName = clsInputValidate::ReadString();
			cout << "Enter Password: ";
			Password = clsInputValidate::ReadString();

			CurrentUser = clsUser::Find(UserName, Password);

			LoginFailed = CurrentUser.IsEmpty();

		} while (LoginFailed);

	}

public:

	static bool ShowLoginScreen() {

		_DrawHeader("\t\t\t\t\t\tLogin Screen");

		clsUtil::NewLineWithoutErasingBuffer();

		_Login();

		system("cls");

		clsShowMainMenueScreen::ShowMainMenueScreen();

		return true;

	}



};

