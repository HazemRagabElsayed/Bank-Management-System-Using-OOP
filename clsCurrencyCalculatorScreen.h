#pragma once

#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"

class clsCurrencyCalculatorScreen : protected clsScreen
{
private:

	static void _PrintCurrency(clsCurrency Currency,string Title ="")
	{
		cout << Title;
		cout << "\nCurrency Card:";
		cout << "\n_____________________________________\n\n";
		cout << "\nCountry        : " << Currency.Country();
		cout << "\nCode           : " << Currency.Code();
		cout << "\nnName          : " << Currency.Name();
		cout << "\nRate(1$)       : " << to_string(Currency.Rate);

		cout << "\n\n_____________________________________\n";

	}

	static string _ReadCurrencyCode(string Message = "") {

		cout << Message;

		string CurrencyCode = clsInputValidate::ReadString();

		while (!clsCurrency::IsCurrencyExist(CurrencyCode)) {

			cout << "\nCurrency is not found, choose another one: ";
			CurrencyCode = clsInputValidate::ReadString();
		}

		return CurrencyCode;
	}

	static short _ReadExchangeAmount() {

		cout << "\n\nEnter Amount To Exchange: ";

		return clsInputValidate::ReadNumber<short>();

	}

	static void _ShowResults(float ExchangeAmount, clsCurrency SourceCurrency,clsCurrency DestCurrency) {

		float Amount = SourceCurrency.ConvertFromCurrencyToUSD(ExchangeAmount);

		cout << "Convert From:" << endl << endl;

		_PrintCurrency(SourceCurrency,"From\n");

		cout << "\n" << to_string(ExchangeAmount) <<
			" " << SourceCurrency.Code() << " = " << to_string(Amount) << " " << "USD" << endl << endl;

		if (DestCurrency.Code() == "USD") {
			return;
		}

			cout << "Converting From USD To:\n";

			Amount = SourceCurrency.ConvertToOtherCurrency(ExchangeAmount, DestCurrency);

			_PrintCurrency(DestCurrency,"\n\nTo\n");

			cout << "\n" << to_string(ExchangeAmount) << " " <<
				SourceCurrency.Code() << " = " << to_string(Amount) << " " << DestCurrency.Code() << endl << endl;

	}

public:

	static void ShowCurrencyCalculatorScreen() {

		

		while(true) {

			system("cls");

			_DrawScreenHeader("\t  Currency Calculator Screen");

			string Currency1Code = _ReadCurrencyCode("\nPlease Enter Currency1 Code:\n");

			clsCurrency Currency1 = clsCurrency::FindByCode(Currency1Code);

			string Currency2Code = _ReadCurrencyCode("\nPlease Enter Currency2 Code:\n");

			clsCurrency Currency2 = clsCurrency::FindByCode(Currency2Code);

			float ExchangeAmount = _ReadExchangeAmount();

			_ShowResults(ExchangeAmount, Currency1, Currency2);


			cout << "Do you want to perform another calculation? y/n ? ";
			
			char Answer = 'n';
			cin >> Answer;

			if (Answer == 'y' || Answer == 'Y') {

			}
			else {
				break;
			}
		}

	}
};

