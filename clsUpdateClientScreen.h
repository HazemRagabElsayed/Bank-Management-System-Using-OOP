#pragma once
class clsUpdateClientScreen :protected clsScreen
{
private:
	static string _ReadAccountNumber() {

		cout << "Please enter Account Number: ";
		string AccountNumber = clsInputValidate::ReadString();
		clsUtil::NewLineWithoutErasingBuffer();

		while (!clsBankClient::IsClientExist(AccountNumber)) {

			cout << "Account Number [" << AccountNumber <<
				"] is not found, choose another one: ";
			AccountNumber = clsInputValidate::ReadString();
			clsUtil::NewLineWithoutErasingBuffer();

		}

		return AccountNumber;



	}

	static clsBankClient _ReadClientUpdatedInfo(clsBankClient& Client) {

		cout << "Update Client Info";

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "_______________________";
		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();

		cout << "Enter First Name: ";
		Client.FirstName = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter Last Name: ";
		Client.LastName = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter Email: ";
		Client.Email = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter Phone: ";
		Client.Phone = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter PinCode: ";
		Client.PinCode = clsInputValidate::ReadString();

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Enter Account Balance: ";
		Client.AccountBalance = clsInputValidate::ReadNumber<float>();

		return Client;
	}

	static void _PrintClientCard(clsBankClient& Client) {

		cout << "Client Card:";
		clsUtil::NewLineWithoutErasingBuffer();

		cout << "____________________________";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "First Name    :" << Client.FirstName;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Last Name     :" << Client.LastName;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Full Name     :" << Client.FullName();
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Email         :" << Client.Email;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Phone         :" << Client.Phone;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Acc. Number   :" << Client.AccountNumber();
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Password      :" << Client.PinCode;
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "Balance       :" << Client.AccountBalance;

		clsUtil::NewLineWithoutErasingBuffer();
		cout << "____________________________";

	}

public:
	static void ShowUpdateClientScreen() {

		if (!_CheckAccessRights(clsUser::enPermissions::UpdateClient)) {
			return;
		}

		_DrawHeader("\t\t\t\t\t   Update Client Screen");

		string AccountNumber = _ReadAccountNumber();

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		_PrintClientCard(Client);


		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineWithoutErasingBuffer();
		

		cout << "Are you sure you want to delete this client y/n? ";
		char Answer;
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			clsUtil::NewLineWithoutErasingBuffer();

			Client = _ReadClientUpdatedInfo(Client);

			clsUtil::NewLineWithoutErasingBuffer();

			switch (Client.Save()) {

			case clsBankClient::EnSaveResults::enSvSuccedded:
				cout << "Account Updated Successfully :-)";
				clsUtil::NewLineWithoutErasingBuffer();
				clsUtil::NewLineWithoutErasingBuffer();
				_PrintClientCard(Client);
				break;

			case clsBankClient::EnSaveResults::enSvFailedEmptyObject:
				cout << "Error : Empty Object";
				break;

			default:
				cout << "Unknown Error";
			}

		}
		else {

		}


	}
};

