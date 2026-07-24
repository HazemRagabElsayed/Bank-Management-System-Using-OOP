#pragma once

#include "clsScreen.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"

class clsTransactionsMenueScreen : protected clsScreen
{
private:
	static void _ShowDepositScreen() {
		//cout << "Deposit Screen Will be here";
		clsDepositScreen::ShowDepositScreen();
	}
	static void _ShowWithdrawScreen() {
		//cout << "Withdraw Screen Will be here";
		clsWithdrawScreen::ShowWithdrawScreen();

	}
	static void _ShowTotalBalancesScreen() {
		//cout << "Total Balances Screen Will be here";
		clsTotalBalancesScreen::ShowTotalBalancesScreen();
	}
	static void _ShowTransferScreen() {
		//cout << "Transfer Screen Will be here";
		clsTransferScreen::ShowTransferScreen();
	}
	//we won't implement this
	static void _ShowTransferLogScreen() {
		cout << "TransferLog Screen Will be here";
	}

	static void _GoBackToTransactionsMenue() {

		clsUtil::NewLineWithoutErasingBuffer();
		clsUtil::NewLineAndEraseBuffer();
		cout << "\t    Press any key to go back to Transactions menue";
		system("pause > 0");
		system("cls");
		ShowTransactionsMenueScreen();
	}

	enum enTransactionsMenueOption {
		enDeposit = 1,
		enWithdraw = 2,
		enTotalBalances = 3,
		enTransfer = 4,
		enTransferLog = 5,
		enMainMenue = 6

	};

	static enTransactionsMenueOption _ReadTransactionsMenueOption() {

		short TransactionsMenueOption =
			clsInputValidate::ReadNumberBetween<short>(1, 8,
				"\t\t\t\tWrong Choice, Choose what do you want to do? [1 to 6]? ");
		return enTransactionsMenueOption(TransactionsMenueOption);

	}

	static void _PerformTransactionsMenueOption(enTransactionsMenueOption TransactionsMenueOption) {

		switch (TransactionsMenueOption) {
		case enDeposit:
			system("cls");
			_ShowDepositScreen();
			_GoBackToTransactionsMenue();
			break;
		case enWithdraw:
			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionsMenue();
			break;
		case enTotalBalances:
			system("cls");
			_ShowTotalBalancesScreen();
			_GoBackToTransactionsMenue();
			break;
		case enTransfer:
			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionsMenue();
			break;
		case enTransferLog:
			system("cls");
			_ShowTransferLogScreen();
			_GoBackToTransactionsMenue();
			break;
		case enMainMenue:
			//this will return to the calling function which is ShowMainMenueScreen()
			break;
		}

	}

public:
	static void ShowTransactionsMenueScreen() {

		if (!_CheckAccessRights(clsUser::enPermissions::Transactions)) {
			return;
		}

		clsScreen::_DrawHeader("\t\t\t\t\t\tTransactions Screen");
		clsScreen::_DrawMenueHeader("\t\t\t\t\t\tTransactions Menue");
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[1] Deposit.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[2] Withdraw.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[3] Total Balances.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[4] Transfer.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[5] Transfer Log.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\t[6] Main Menue.";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t      =================================================";
		clsUtil::NewLineWithoutErasingBuffer();
		cout << "\t\t\t\tChoose what do you want to do? [1 to 6]? ";
		_PerformTransactionsMenueOption(_ReadTransactionsMenueOption());


	}
};

