#pragma once

#include <iostream>
#include "clsUtil.h"
#include "clsDate.h"
#include "Global.h"

using namespace std;

class clsScreen
{
protected:
    static void _DrawScreenHeader(string Title, string SubTitle = "")
    {
        cout << clsUtil::Tabs(5) << "______________________________________";
        cout << "\n\n" << clsUtil::Tabs(5) << "  " << Title;

       

        if (SubTitle != "")
        {
            cout << "\n" << clsUtil::Tabs(5) << "  " << SubTitle;
        }
        cout << "\n" << clsUtil::Tabs(5) << "______________________________________\n\n";

        cout << clsUtil::Tabs(5) << "User: " << CurrentUser.UserName << endl;
        cout << clsUtil::Tabs(5) << "Date: " << clsDate::DateToString(clsDate()) << "\n\n";
    }
    static bool CheckAccessRights(clsUser::enPermissions Permission)
    {

        if (!CurrentUser.CheckAccessPermission(Permission))
        {
            cout << "\t\t\t\t\t______________________________________";
            cout << "\n\n\t\t\t\t\t  Access Denied! Contact your Admin.";
            cout << "\n\t\t\t\t\t______________________________________\n\n";
            return false;
        }
        else
        {
            return true;
        }

    }
    

};

