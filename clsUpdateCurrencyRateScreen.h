#pragma once

#include "clsScreen.h"
#include "clsInputValidate.h"

class clsUpdateCurrencyRateScreen : protected clsScreen
{
	static void _PrintCurrency(clsCurrency Currency)
	{
		cout << "\nCurrency Card:";
		cout << "\n_____________________________________\n\n";
		cout << "\nCountry        : " << Currency.Country();
		cout << "\nCode           : " << Currency.Code();
		cout << "\nnName          : " << Currency.Name();
		cout << "\nRate(1$)       : " << to_string(Currency.Rate);

		cout << "\n\n_____________________________________\n";

	}

	static void _UpdateCurrencyRate(clsCurrency & Currency) {

		cout << "\nUpdate Currency Rate:";
		cout << "\n___________________\n";

		cout << "\nEnter New Rate:";

		float Rate = clsInputValidate::ReadNumber<short>();

		Currency.UpdateRate(Rate);

	}

	static string _ReadCurrencyCode() {

		cout << "\nPlease Enter CurrencyCode:";

		string CurrencyCode = clsInputValidate::ReadString();

		return CurrencyCode;
	}

public:

	static void ShowUpdateCurrencyRateScreen() {

		_DrawScreenHeader("\t  Update Currency Screen");

		string CurrencyCode = _ReadCurrencyCode();

		while (!clsCurrency::IsCurrencyExist(CurrencyCode)) {

			cout << "\nCurrency is not found, choose another one: ";
			CurrencyCode = clsInputValidate::ReadString();
		}

		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);

		_PrintCurrency(Currency);

		cout << "\n\nAre you sure you want to update the rate of this Currency y/n? ";

		char Answer = 'n';
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y') {

			_UpdateCurrencyRate(Currency);

			cout << "\nCurrency Rate Updated Successfully :-)\n";

			_PrintCurrency(Currency);
		}

	}
};

