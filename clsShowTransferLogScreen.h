#pragma once

#include "clsScreen.h"
#include "clsBankClient.h"

class clsShowTransferLogScreen : protected clsScreen
{
private:
    static void _PrintTrasferLogRecordLine(clsBankClient::stTransferLogRecord TransferLogRecord)
    {

        cout << setw(8) << left << "" << "| " << setw(25) << left << TransferLogRecord.DateTime;
        cout << "| " << setw(10) << left << TransferLogRecord.SourceAccountNumber;
        cout << "| " << setw(10) << left << TransferLogRecord.DestinationAccountNumber;
        cout << "| " << setw(10) << left << TransferLogRecord.TransferAmount;
        cout << "| " << setw(10) << left << TransferLogRecord.SourceBalanceAfter;
        cout << "| " << setw(10) << left << TransferLogRecord.DestinationBalanceAfter;
        cout << "| " << setw(10) << left << TransferLogRecord.UserName;

    }

public:


    static void ShowTransferLogScreen()
    {

        //if (!CheckAccessRights(clsUser::enPermissions::pListClients))
        //{
        //    return;
        //}

        vector <clsBankClient::stTransferLogRecord> vTransferLogRecords = clsBankClient::GetTransfersLogList();
        string Title = "\t  Transfer Log List Screen";
        string SubTitle = "\t    (" + to_string(vTransferLogRecords.size()) + ") Record(s).";

        _DrawScreenHeader(Title, SubTitle);


        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(25) << "Date/Time";
        cout << "| " << left << setw(10) << "s.Acct";
        cout << "| " << left << setw(10) << "d.Acct";
        cout << "| " << left << setw(10) << "Amount";
        cout << "| " << left << setw(10) << "s.Balance";
        cout << "| " << left << setw(10) << "d.Balance";
        cout << "| " << left << setw(10) << "User";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        if (vTransferLogRecords.size() == 0)
            cout << "\t\t\t\tNo Transfers Log Available In the System!";
        else

            for (clsBankClient::stTransferLogRecord & TransferLogRecord : vTransferLogRecords)
            {

                _PrintTrasferLogRecordLine(TransferLogRecord);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

    }

};

