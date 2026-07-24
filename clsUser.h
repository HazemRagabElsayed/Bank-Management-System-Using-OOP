#pragma once

#include "clsPerson.h"
#include "clsString.h"
#include <vector>
#include <string>
#include <fstream>
#include "Global.h"

class clsUser :public clsPerson
{
private:

	string _UserName = "";
	string _Password = "";
	int _Permissions = 0;
	enum enMode { UpdateMode = 1, AddNewMode = 2, EmptyMode = 3 };
	enMode _Mode = enMode::EmptyMode;
	bool _MarkedForDelete = false;

	static clsUser _ConvertLineToUserObject(string Line, string Separator = "#//#") {

		vector<string> UserLines = clsString::Split(Line, Separator);

		return clsUser(enMode::UpdateMode, UserLines[0], UserLines[1], UserLines[2], UserLines[3],
			UserLines[4], UserLines[5],stoi(UserLines[6]));

	}

	static string _ConvertUserObjectToLine(clsUser& User, string Separator = "#//#") {

		return User.FirstName     + Separator
			 + User.LastName	  + Separator
			 + User.Email         + Separator
			 + User.Phone         + Separator
			 + User.UserName()    + Separator
			 + User.Password      + Separator
			+ to_string(User.Permissions);

	}

	static vector <clsUser> _LoadUsersDataFromFile() {

		fstream MyFile("Users.txt", ios::in);
		vector <clsUser> Users;

		if (MyFile.is_open()) {
			string Line;
			while (getline(MyFile, Line)) {

				Users.push_back(_ConvertLineToUserObject(Line));

			}
			MyFile.close();
			return Users;
		}

	}

	static void _SaveUsersDataToFile(vector <clsUser> Users) {

		fstream MyFile("Users.txt", ios::out);

		if (MyFile.is_open()) {

			for (clsUser& User : Users) {

				if (User._MarkedForDelete == false) {
					MyFile << _ConvertUserObjectToLine(User) << "\n";
				}
				
			}
			MyFile.close();
		}

	}

	void _AddDataLineToFile(string Line, string Separator="#//#") {

		fstream MyFile("Users.txt", ios::out | ios::app);

		if (MyFile.is_open()) {

			MyFile << Line << "\n";
			MyFile.close();

		}

	}

	void _AddNew() {
		_AddDataLineToFile(_ConvertUserObjectToLine(*this));
	}

	void _Update() {

		vector <clsUser> Users = _LoadUsersDataFromFile();

		for (clsUser& User : Users) {
			if (User.UserName() == UserName()) {
				User = *this;
				break;
			}
		}
		_SaveUsersDataToFile(Users);
	}

	static clsUser _GetEmptyUserObject() {
		return clsUser(enMode::EmptyMode, "", "", "", "",
			"", "", 0);
	}


public:

	string UserName() {
		return _UserName;
	}

	string GetPassword() {
		return _Password;
	}
	void SetPassword(string Password) {
		_Password = Password;
	}

	_declspec(property(put = SetPassword, get = GetPassword)) string Password;

	enMode GetMode() {
		return _Mode;
	}
	void SetMode(enMode Mode) {
		_Mode = Mode;
	}

	_declspec(property(put = SetMode, get = GetMode)) enMode Mode;

	int GetPermissions() {
		return _Permissions;
	}
	void SetPermissions(int Permissions) {
		_Permissions = Permissions;
	}
	_declspec(property(put = SetPermissions, get = GetPermissions)) int Permissions;

	clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone,
		string UserName, string Password, int Permissions):
		clsPerson(FirstName, LastName, Email, Phone) {

		_Mode = Mode;
		_UserName = UserName;
		_Password = Password;
		_Permissions = Permissions;
		_MarkedForDelete = false;

	}

	bool IsEmpty() {
		return _Mode == enMode::EmptyMode;
	}

	static bool IsUserExist(string UserName) {

		return !clsUser::Find(UserName).IsEmpty();

	}

	static bool IsUserExist(string UserName, string Password) {
		return !clsUser::Find(UserName,Password).IsEmpty();
	}

	static clsUser Find(string UserName, string Password) {

		fstream MyFile("Users.txt", ios::in);
		if (MyFile.is_open()) {

			string Line;
			while (getline(MyFile, Line)) {

				clsUser User = _ConvertLineToUserObject(Line);

				if (User.UserName() == UserName && User.Password == Password)
				{
					MyFile.close();
					return User;
				}
			}

			MyFile.close();
			return _GetEmptyUserObject();
		}

	}

	static clsUser Find(string UserName) {

		fstream MyFile("Users.txt", ios::in);
		if (MyFile.is_open()) {

			string Line;
			while (getline(MyFile, Line)) {

				clsUser User = _ConvertLineToUserObject(Line);

				if (User.UserName() == UserName)
				{
					MyFile.close();
					return User;
				}
			}

			MyFile.close();
			return _GetEmptyUserObject();
		}

	}

	static clsUser GetAddNewUserObject(string UserName) {
		return clsUser(enMode::AddNewMode, "", "", "", "",
			UserName, "",0);
	}

	enum enSaveResults{svFailedEmptyObject = 0, svSuccedded = 1, svFailedUserExists = 2};

	enSaveResults Save() {
		switch (_Mode) {
		case enMode::EmptyMode:
			return enSaveResults::svFailedEmptyObject;
		case enMode::AddNewMode:
			if (clsUser::IsUserExist(UserName())) {
				return enSaveResults::svFailedUserExists;
			}
			else 
			{
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResults::svSuccedded;
			}
		case enMode::UpdateMode:
			_Update();
			return enSaveResults::svSuccedded;
		}
	}

	static vector <clsUser> GetUsersList() {
		return _LoadUsersDataFromFile();
	}

	enum enPermissions{ 

		None           = 0,
		ShowClientList = 1,
		AddNewClient   = 2,
		DeleteClient   = 4,
		UpdateClient   = 8,
		FindClient     = 16,
		Transactions   = 32,
		ManageUsers    = 64,
		All            = -1,
		//NotSet = 256,
		//NoSet  = 512,

	};

	//Need to be Implemented Again from Scrach
	bool Delete() {

		vector <clsUser> Users = _LoadUsersDataFromFile();

		for (clsUser& User : Users) {

			if (User.UserName() == UserName()) {
				User._MarkedForDelete = true;
				_SaveUsersDataToFile(Users);
				*this = _GetEmptyUserObject();
				return true;
			}

		}
		return false;
	}

    bool CheckAccessPermissions(enPermissions Permission) {
		if (Permission == All) {
			return true;
		}
		if ((Permission & this->Permissions) == Permission) {
			return true;
		}
		return false;
	}

};

