#pragma once

#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"

class clsFindCurrencyScreen : protected clsScreen
{
private:

	enum EnFindCurrencyOption{eCode = 1, eCountry = 2};

	static EnFindCurrencyOption _ReadFindCurrencyOption() {

		cout << "Find By: [1] Code or [2] Country ? ";

		short FindCurrencyOption = clsInputValidate::ReadNumberBetween<short>(1,2, "Invalid Choice, Please Enter Number From 1 to 2\n");

		return EnFindCurrencyOption(FindCurrencyOption);

	}

	static string _ReadCurrencyCode() {
		
		cout << "\nPlease Enter CurrencyCode:";

		string CurrencyCode = clsInputValidate::ReadString();

		return CurrencyCode;
	}
	static string _ReadCountryName() {

		cout << "\nPlease Enter Country Name:";

		string CountryName = clsInputValidate::ReadString();

		return CountryName;
	}

	static void _PrintCurrency(clsCurrency Currency)
	{
		cout << "\nCurrency Card:";
		cout << "\n___________________";
		cout << "\nCountry        : " << Currency.Country();
		cout << "\nCode           : " << Currency.Code();
		cout << "\nnName          : " << Currency.Name();
		cout << "\nRate(1$)       : " << to_string(Currency.Rate);

		cout << "\n___________________\n";

	}

public:
	static void ShowFindCurrencyScreen() {


		_DrawScreenHeader("\t  Find Currency Screen");

		EnFindCurrencyOption FindCurrencyOption = _ReadFindCurrencyOption();

			if (eCode == FindCurrencyOption) {
				clsCurrency Currency = clsCurrency::FindByCode(_ReadCurrencyCode());

				if (!Currency.IsEmpty()) {
					cout << "\nCurrency Found :-)\n";
					_PrintCurrency(Currency);
				}
				else {
					cout << "\nCurrency Not Found :-(\n";
				}
			}
			else if (eCountry == FindCurrencyOption) {
				clsCurrency Currency = clsCurrency::FindByCountry(_ReadCountryName());

				if (!Currency.IsEmpty()) {
					cout << "\nCurrency Found :-)\n";
					_PrintCurrency(Currency);
				}
				else {
					cout << "\nCurrency Not Found :-(\n";
				}
			}



	}
};

