#pragma 
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsShowTransferScreen : protected clsScreen
{

private:

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";

    }

    static string _ReadAccountNumberToTransferFrom()
    {
        string AccountNumber = "";
        cout << "\nPlease enter AccountNumber to Transfer From: ";

        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        return AccountNumber;
    }
    static string _ReadAccountNumberToTransferTo()
    {
        string AccountNumber = "";
        

        cout << "\nPlease enter AccountNumber to Transfer To: ";

        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        return AccountNumber;
    }
    static float _ReadAmount(clsBankClient SourceClient)
    {
        float Amount;

        cout << "\nEnter Transfer Amount? ";

        Amount = clsInputValidate::ReadNumber<float>();

        while (Amount > SourceClient.AccountBalance)
        {
            cout << "\nAmount Exceeds the available Balance, Enter another Amount ? ";
            Amount = clsInputValidate::ReadNumber<float>();
        }

        return Amount;
    }

    



public:
	static void ShowTransferScreen() {

        _DrawScreenHeader("\t   Transfer Screen");

        clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumberToTransferFrom());

        _PrintClient(SourceClient);

        clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumberToTransferTo());

        _PrintClient(DestinationClient);

        double TransferAmount = _ReadAmount(SourceClient);

        cout << "\nAre you sure you want to perform this operation? y/n? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {

            if (SourceClient.Transfer(TransferAmount, DestinationClient,CurrentUser.UserName)) {

                cout << "\nTransfer  done Successfully\n";
            }
            else {
                cout << "\nTransfer Failed\n";
            }

        }

        _PrintClient(SourceClient);
        _PrintClient(DestinationClient);
        
	}
};

