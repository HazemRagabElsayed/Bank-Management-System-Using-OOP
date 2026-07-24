#pragma once

#include <iostream>
#include "clsUtil.h"
#include "Global.h"

using namespace std;

class clsScreen
{
protected:

	static void _DrawHeader(string Title, string Subtitle = "") {

		cout << "\t\t\t\t_____________________________________________";
		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();
		cout << Title;
		clsUtil::NewLineWithoutErasingBuffer();
		if (Subtitle != "") {
			cout << Subtitle;
			clsUtil::NewLineWithoutErasingBuffer();
		}

		cout << "\t\t\t\t_____________________________________________";
		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();




	}

	static void _DrawMenueHeader(string Title) {

			cout << "\t\t\t      =================================================";
			clsUtil::NewLineWithoutErasingBuffer();
			cout << Title;
			clsUtil::NewLineWithoutErasingBuffer();
			cout << "\t\t\t      =================================================";
	
	}

	//Need to be implemented again
	static bool _CheckAccessRights(clsUser::enPermissions Permission) {

		if (!CurrentUser.CheckAccessPermissions(Permission)) {
			_DrawHeader("\t\t\t\t\tAccess Denied! Contact your Admin.");
			return false;
		}
		return true;

	}


};

