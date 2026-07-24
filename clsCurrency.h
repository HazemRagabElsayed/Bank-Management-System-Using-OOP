#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include "clsString.h"

using namespace std;

class clsCurrency
{
private:


	static string _ConvertCurrencyObjectToLine(clsCurrency Currency, string Separator = "#//#") {

		string CurrencyLine = "";
		CurrencyLine += Currency.Country() + Separator;
		CurrencyLine += Currency.Code() + Separator;
		CurrencyLine += Currency.Name() + Separator;
		CurrencyLine += to_string(Currency.Rate);
		return CurrencyLine;
	}
	static clsCurrency _ConvertLineToCurrencyObject(string Line, string Separator = "#//#") {

		vector <string> vCurrencyLine = clsString::Split(Line, Separator);

		return clsCurrency(enMode::UpdateMode, vCurrencyLine[0], vCurrencyLine[1],
			vCurrencyLine[2], stod(vCurrencyLine[3]));

	}

	static vector <clsCurrency> _LoadCurrencyDateToFile() {

		fstream MyFile;
		vector <clsCurrency> vCurrencies;

		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line)) {

				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
				vCurrencies.push_back(Currency);

			}

			MyFile.close();
			return vCurrencies;

		}
	}

	void _SaveCurrenciesToFile(vector <clsCurrency> vCurrencies) {

		fstream MyFile;

		MyFile.open("Currencies.txt", ios::out);

		if (MyFile.is_open()) {


			for (clsCurrency& Currency : vCurrencies) {

				MyFile << _ConvertCurrencyObjectToLine(Currency) << endl;
			}

			MyFile.close();

		}
	}

	static clsCurrency _GetEmptyCurrencyObject() {
		return clsCurrency(enMode::EmptyMode, "", "","",0);
	}

	void _Update() {

		vector <clsCurrency> _vCurrencies;
		_vCurrencies = _LoadCurrencyDateToFile();

		for (clsCurrency& C : _vCurrencies)
		{
			if (C.Code() == _Code)
			{
				C = *this;
				break;
			}

		}

		_SaveCurrenciesToFile(_vCurrencies);
	}

	enum enMode { EmptyMode = 0, UpdateMode = 1 };

	enMode _Mode;
	string _Country;
	string _Code;
	string _Name;
	float _Rate;

public:
	
	clsCurrency(enMode Mode, string Country, string Code, string Name, float Rate) {

		_Mode = Mode;
		_Country = Country;
		_Code = Code;
		_Name = Name;
		_Rate = Rate;
	}

	bool IsEmpty() {
		return (enMode::EmptyMode == _Mode);
	}

	string Country() {
		return _Country;
	}
	string Code() {
		return _Code;
	}
	string Name() {
		return _Name;
	}

	float GetRate() {
		return _Rate;
	}
	void UpdateRate(float NewRate) {

		_Rate = NewRate;
		_Update();
	
	}


	float ConvertFromCurrencyToUSD(float CurrencyAmount) {
		return CurrencyAmount / _Rate;
	}
	float ConvertToOtherCurrency(float CurrencyAmount,clsCurrency DestCurrency) {

		float AmountInUSD = ConvertFromCurrencyToUSD(CurrencyAmount);

		if (DestCurrency.Code() == "USD") {
			return AmountInUSD;
		}

		return AmountInUSD * DestCurrency.GetRate();
	}
	//to be replaced

	__declspec(property(put = UpdateRate, get = GetRate)) float Rate;

	static bool IsCurrencyExist(string Code) {
		clsCurrency Currency = clsCurrency::FindByCode(Code);
		return (!Currency.IsEmpty());
	}

	static clsCurrency FindByCountry(string Country) {

		Country = clsString::UpperAllString(Country);

		fstream MyFile;

		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line)) {

				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);

				if (clsString::UpperAllString(Currency.Country()) == Country) {

					MyFile.close();
					return Currency;

				}

			}

			MyFile.close();

		}

		return _GetEmptyCurrencyObject();


	}
	static clsCurrency FindByCode(string Code) {

		Code = clsString::UpperAllString(Code);

		fstream MyFile;

		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open()) {

			string Line;

			while (getline(MyFile, Line)) {

				clsCurrency Currency = _ConvertLineToCurrencyObject(Line);

					if (Currency.Code() == Code) {

						MyFile.close();
						return Currency;

					}

			}

			MyFile.close();

		}

		return _GetEmptyCurrencyObject();
	}

	static vector <clsCurrency> GetCurrenciesList() {

		return _LoadCurrencyDateToFile();
	
	}

};



















//#pragma once
//
//#include<iostream>
//#include<string>
//#include "clsString.h"
//#include <vector>
//#include <fstream>
//class clsCurrency
//{
//
//private:
//
//    enum enMode { EmptyMode = 0, UpdateMode = 1 };
//    enMode _Mode;
//
//    string _Country;
//    string _CurrencyCode;
//    string _CurrencyName;
//    float _Rate;
//
//    static clsCurrency _ConvertLinetoCurrencyObject(string Line, string Seperator = "#//#")
//    {
//        vector<string> vCurrencyData;
//        vCurrencyData = clsString::Split(Line, Seperator);
//
//        return clsCurrency(enMode::UpdateMode, vCurrencyData[0], vCurrencyData[1], vCurrencyData[2],
//            stod(vCurrencyData[3]));
//
//    }
//
//    static string _ConverCurrencyObjectToLine(clsCurrency Currency, string Seperator = "#//#")
//    {
//
//        string stCurrencyRecord = "";
//        stCurrencyRecord += Currency.Country() + Seperator;
//        stCurrencyRecord += Currency.CurrencyCode() + Seperator;
//        stCurrencyRecord += Currency.CurrencyName() + Seperator;
//        stCurrencyRecord += to_string(Currency.Rate());
//
//        return stCurrencyRecord;
//
//    }
//
//    static  vector <clsCurrency> _LoadCurrencysDataFromFile()
//    {
//
//        vector <clsCurrency> vCurrencys;
//
//        fstream MyFile;
//        MyFile.open("Currencies.txt", ios::in);//read Mode
//
//        if (MyFile.is_open())
//        {
//
//            string Line;
//
//            while (getline(MyFile, Line))
//            {
//
//                clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
//
//                vCurrencys.push_back(Currency);
//            }
//
//            MyFile.close();
//
//        }
//
//        return vCurrencys;
//
//    }
//
//    static void _SaveCurrencyDataToFile(vector <clsCurrency> vCurrencys)
//    {
//
//        fstream MyFile;
//        MyFile.open("Currencies.txt", ios::out);//overwrite
//
//        string DataLine;
//
//        if (MyFile.is_open())
//        {
//
//            for (clsCurrency& C : vCurrencys)
//            {
//                DataLine = _ConverCurrencyObjectToLine(C);
//                MyFile << DataLine << endl;
//
//
//
//            }
//
//            MyFile.close();
//
//        }
//
//    }
//
//    void _Update()
//    {
//        vector <clsCurrency> _vCurrencys;
//        _vCurrencys = _LoadCurrencysDataFromFile();
//
//        for (clsCurrency& C : _vCurrencys)
//        {
//            if (C.CurrencyCode() == CurrencyCode())
//            {
//                C = *this;
//                break;
//            }
//
//        }
//
//        _SaveCurrencyDataToFile(_vCurrencys);
//
//    }
//
//    static clsCurrency _GetEmptyCurrencyObject()
//    {
//        return clsCurrency(enMode::EmptyMode, "", "", "", 0);
//    }
//
//public:
//
//    clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate)
//    {
//        _Mode = Mode;
//        _Country = Country;
//        _CurrencyCode = CurrencyCode;
//        _CurrencyName = CurrencyName;
//        _Rate = Rate;
//    }
//
//    static vector <clsCurrency> GetAllUSDRates()
//    {
//
//        return _LoadCurrencysDataFromFile();
//
//    }
//
//    bool IsEmpty()
//    {
//        return (_Mode == enMode::EmptyMode);
//    }
//
//    string Country()
//    {
//        return _Country;
//    }
//
//    string CurrencyCode()
//    {
//        return _CurrencyCode;
//    }
//
//    string CurrencyName()
//    {
//        return _CurrencyName;
//    }
//
//    void UpdateRate(float NewRate)
//    {
//        _Rate = NewRate;
//        _Update();
//    }
//
//    float Rate()
//    {
//        return _Rate;
//    }
//
//
//    static   clsCurrency FindByCode(string CurrencyCode)
//    {
//
//        CurrencyCode = clsString::UpperAllString(CurrencyCode);
//
//        fstream MyFile;
//        MyFile.open("Currencies.txt", ios::in);//read Mode
//
//        if (MyFile.is_open())
//        {
//            string Line;
//            while (getline(MyFile, Line))
//            {
//                clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
//                if (Currency.CurrencyCode() == CurrencyCode)
//                {
//                    MyFile.close();
//                    return Currency;
//                }
//            }
//
//            MyFile.close();
//
//        }
//
//        return _GetEmptyCurrencyObject();
//
//    }
//
//    static   clsCurrency FindByCountry(string Country)
//    {
//        Country = clsString::UpperAllString(Country);
//
//        fstream MyFile;
//        MyFile.open("Currencies.txt", ios::in);//read Mode
//
//        if (MyFile.is_open())
//        {
//            string Line;
//            while (getline(MyFile, Line))
//            {
//                clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
//                if (clsString::UpperAllString(Currency.Country()) == Country)
//                {
//                    MyFile.close();
//                    return Currency;
//                }
//
//            }
//
//            MyFile.close();
//
//        }
//
//        return _GetEmptyCurrencyObject();
//
//    }
//
//    static bool IsCurrencyExist(string CurrencyCode)
//    {
//        clsCurrency C1 = clsCurrency::FindByCode(CurrencyCode);
//        return (!C1.IsEmpty());
//
//    }
//
//    static vector <clsCurrency> GetCurrenciesList()
//    {
//        return _LoadCurrencysDataFromFile();
//    }
//};