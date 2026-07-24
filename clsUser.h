#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include "clsUtil.h"
#include <vector>
#include <fstream>

const short EncryptionKey = 2;

using namespace std;
class clsUser : public clsPerson
{
private:

    enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
    enMode _Mode;
    string _UserName;
    string _Password;
    //string _DateTime;
    int _Permissions;

    bool _MarkedForDelete = false;
    struct stLoginRegisterRecord;

    static clsUser _ConvertLinetoUserObject(string Line, string Seperator = "#//#")
    {
        vector<string> vUserData;
        vUserData = clsString::Split(Line, Seperator);

        return clsUser(enMode::UpdateMode, vUserData[0], vUserData[1], vUserData[2],
            vUserData[3], vUserData[4], clsUtil::DecryptText(vUserData[5], EncryptionKey), stoi(vUserData[6]));

    }

    static stLoginRegisterRecord _ConvertLoginRegisterLineToRecord(string Line, string Seperator = "#//#")
    {
        vector<string> vLoginRegisterRecords;
        vLoginRegisterRecords = clsString::Split(Line, Seperator);

        stLoginRegisterRecord LoginRegisterRecord;
        LoginRegisterRecord.DateTime = vLoginRegisterRecords[0];
        LoginRegisterRecord.UserName = vLoginRegisterRecords[1];
        LoginRegisterRecord.Password = clsUtil::DecryptText(vLoginRegisterRecords[2], EncryptionKey);
        LoginRegisterRecord.Permissions = stoi(vLoginRegisterRecords[3]);

     
        return LoginRegisterRecord;
    }

    static string _ConverUserObjectToLine(clsUser User, string Seperator = "#//#")
    {

        string UserRecord = "";
        UserRecord += User.FirstName + Seperator;
        UserRecord += User.LastName + Seperator;
        UserRecord += User.Email + Seperator;
        UserRecord += User.Phone + Seperator;
        UserRecord += User.UserName + Seperator;
        UserRecord += clsUtil::EncryptText(User.Password, EncryptionKey) + Seperator;
        UserRecord += to_string(User.Permissions);

        return UserRecord;

    }

    //static string _ConverRegisterLoginsToLine(string Seperator = "#//#")
    //{
    //
    //    string RegisterLoginsRecord = "";
    //
    //    RegisterLoginsRecord += LoginRegisterRecord.DateTime + Seperator;
    //    RegisterLoginsRecord += LoginRegisterRecord.UserName + Seperator;
    //    RegisterLoginsRecord += LoginRegisterRecord.Password + Seperator;
    //    RegisterLoginsRecord += to_string(LoginRegisterRecord.Permissions);
    //
    //    return RegisterLoginsRecord;
    //
    //}


     //string _ConverRegisterLoginsToLine(string Seperator = "#//#")
     //{

     //   string RegisterLoginsRecord = "";

     //   RegisterLoginsRecord += clsDate::GetSystemDateTimeString() + Seperator;
     //   RegisterLoginsRecord += UserName + Seperator;
     //   RegisterLoginsRecord += Password + Seperator;
     //   RegisterLoginsRecord += to_string(Permissions);

     //   return RegisterLoginsRecord;

     //}


    string _PrepareLogInRecord(string Seperator = "#//#")
    {
        string LoginRecord = "";
        LoginRecord += clsDate::GetSystemDateTimeString() + Seperator;
        LoginRecord += UserName + Seperator;
        LoginRecord += clsUtil::EncryptText(Password, EncryptionKey) + Seperator;
        LoginRecord += to_string(Permissions);
        return LoginRecord;
    }

    static  vector <clsUser> _LoadUsersDataFromFile()
    {

        vector <clsUser> vUsers;

        fstream MyFile;
        MyFile.open("Users.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {

            string Line;


            while (getline(MyFile, Line))
            {

                clsUser User = _ConvertLinetoUserObject(Line);

                vUsers.push_back(User);
            }

            MyFile.close();

        }

        return vUsers;

    }

    //static  vector <clsUser> _LoadUsersLogDataFromFile()
    //{
    // 
    //    vector <clsUser> vUsers;
    // 
    //    fstream MyFile;
    //    MyFile.open("LoginRegister.txt", ios::in);//read Mode
    // 
    //    if (MyFile.is_open())
    //    {
    // 
    //        string Line;
    // 
    // 
    //        while (getline(MyFile, Line))
    //        {
    // 
    //            clsUser User = _ConvertLogLinetoUserLObject(Line);
    // 
    //            vUsers.push_back(User);
    //        }
    // 
    //        MyFile.close();
    // 
    //    }
    // 
    //    return vUsers;
    // 
    //}

  

    static void _SaveUsersDataToFile(vector <clsUser> vUsers)
    {

        fstream MyFile;
        MyFile.open("Users.txt", ios::out);//overwrite

        string DataLine;

        if (MyFile.is_open())
        {

            for (clsUser U : vUsers)
            {
                if (U.MarkedForDeleted() == false)
                {
                    //we only write records that are not marked for delete.  
                    DataLine = _ConverUserObjectToLine(U);
                    MyFile << DataLine << endl;

                }

            }

            MyFile.close();

        }

    }

    void _Update()
    {
        vector <clsUser> _vUsers;
        _vUsers = _LoadUsersDataFromFile();

        for (clsUser& U : _vUsers)
        {
            if (U.UserName == UserName)
            {
                U = *this;
                break;
            }

        }

        _SaveUsersDataToFile(_vUsers);

    }

    void _AddNew()
    {

        _AddDataLineToFile(_ConverUserObjectToLine(*this));
    }

    void _AddDataLineToFile(string  stDataLine)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }

    }

    static clsUser _GetEmptyUserObject()
    {
        return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    //void _RegisterLoginInToLogFile() {
    //    fstream MyFile;
    //
    //    MyFile.open("LoginRegister.txt", ios::out | ios::app);
    //
    //    string LoginLine = _ConverRegisterLoginsToLine();
    //
    //    if (MyFile.is_open()) {
    //
    //        MyFile << LoginLine << endl;
    //        MyFile.close();
    //    }
    //
    //}

public:

    enum enPermissions {
        eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
        pUpdateClients = 8, pFindClient = 16, pTranactions = 32, pManageUsers = 64, pShowLogInRegister = 128
    };

    struct stLoginRegisterRecord {
        string DateTime="";
        string UserName="";
        string Password="";
        int Permissions=0;
    };


    clsUser(enMode Mode, string FirstName, string LastName,
        string Email, string Phone, string UserName, string Password,
        int Permissions) :
        clsPerson(FirstName, LastName, Email, Phone)

    {
        _Mode = Mode;
        _UserName = UserName;
        _Password = Password;
        _Permissions = Permissions;
        /*_DateTime = DateTime;*/
    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    bool MarkedForDeleted()
    {
        return _MarkedForDelete;
    }

    string GetUserName()
    {
        return _UserName;
    }

    void SetUserName(string UserName)
    {
        _UserName = UserName;
    }

    __declspec(property(get = GetUserName, put = SetUserName)) string UserName;

    void SetPassword(string Password)
    {
        _Password = Password;
    }

    string GetPassword()
    {
        return _Password;
    }
    __declspec(property(get = GetPassword, put = SetPassword)) string Password;

    void SetPermissions(int Permissions)
    {
        _Permissions = Permissions;
    }

    int GetPermissions()
    {
        return _Permissions;
    }
    __declspec(property(get = GetPermissions, put = SetPermissions)) int Permissions;

    //void SetDateTime(string DateTime)
    //{
    //    _DateTime = DateTime;
    //}
    //string GetDateTime()
    //{
    //    return _DateTime;
    //}
    //__declspec(property(get = GetDateTime, put = SetDateTime)) string DateTime;

    static clsUser Find(string UserName)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLinetoUserObject(Line);
                if (User.UserName == UserName)
                {
                    MyFile.close();
                    return User;
                }
            }

            MyFile.close();

        }

        return _GetEmptyUserObject();
    }

    static clsUser Find(string UserName, string Password)
    {

        fstream MyFile;
        MyFile.open("Users.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertLinetoUserObject(Line);
                if (User.UserName == UserName && User.Password == Password)
                {
                    MyFile.close();
                    return User;
                }

            }

            MyFile.close();

        }
        return _GetEmptyUserObject();
    }

    enum enSaveResults { svFailedEmptyObject = 0, svSucceeded = 1, svFailedUserExists = 2 };

    enSaveResults Save()
    {

        switch (_Mode)
        {
        case enMode::EmptyMode:
        {
            if (IsEmpty())
            {
                return enSaveResults::svFailedEmptyObject;
            }
        }

        case enMode::UpdateMode:
        {
            _Update();
            return enSaveResults::svSucceeded;

            break;
        }

        case enMode::AddNewMode:
        {
            //This will add new record to file or database
            if (clsUser::IsUserExist(_UserName))
            {
                return enSaveResults::svFailedUserExists;
            }
            else
            {
                _AddNew();
                //We need to set the mode to update after add new
                _Mode = enMode::UpdateMode;
                return enSaveResults::svSucceeded;
            }

            break;
        }
        }

    }

    static bool IsUserExist(string UserName)
    {

        clsUser User = clsUser::Find(UserName);
        return (!User.IsEmpty());
    }

    bool Delete()
    {
        vector <clsUser> _vUsers;
        _vUsers = _LoadUsersDataFromFile();

        for (clsUser& U : _vUsers)
        {
            if (U.UserName == _UserName)
            {
                U._MarkedForDelete = true;
                break;
            }

        }

        _SaveUsersDataToFile(_vUsers);

        *this = _GetEmptyUserObject();

        return true;

    }

    static clsUser GetAddNewUserObject(string UserName)
    {
        return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
    }

    static vector <clsUser> GetUsersList()
    {
        return _LoadUsersDataFromFile();
    }

    bool CheckAccessPermission(enPermissions Permission)
    {
        if (this->Permissions == enPermissions::eAll)
            return true;

        if ((Permission & this->Permissions) == Permission)
            return true;
        else
            return false;

    }

    
    //void SaveLogin() {
    //    _RegisterLoginInToLogFile();
    //}

    void RegisterLogIn()
    {

        string stDataLine = _PrepareLogInRecord();

        fstream MyFile;
        MyFile.open("LoginRegister.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }

    }

    static  vector <stLoginRegisterRecord> GetLoginRegisterList()
    {

        vector <stLoginRegisterRecord> vLoginRegisterRecords;

        fstream MyFile;
        MyFile.open("LoginRegister.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {

            string LoginRegisterLine;


            while (getline(MyFile, LoginRegisterLine))
            {

                stLoginRegisterRecord LoginRegisterRecord = _ConvertLoginRegisterLineToRecord(LoginRegisterLine);

                vLoginRegisterRecords.push_back(LoginRegisterRecord);
            }

            MyFile.close();

        }

        return vLoginRegisterRecords;

    }


};

