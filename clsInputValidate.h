#pragma once

#include <iostream>
#include <string>
#include<cstdlib>
#include "clsDate.h"

using namespace std;

class clsInputValidate
{
public:

	template<typename t> static bool IsNumberBetween(t Number, t From, t To)
	{
		if (Number >= From && Number <= To)
			return true;
		else
			return false;
	}

	static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
	{
		//Date>=From && Date<=To
		if ((clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1SameAsDate2(Date, From))
			&&
			(clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1SameAsDate2(Date, To))
			)
		{
			return true;
		}

		//Date>=To && Date<=From
		if ((clsDate::IsDate1AfterDate2(Date, To) || clsDate::IsDate1SameAsDate2(Date, To))
			&&
			(clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1SameAsDate2(Date, From))
			)
		{
			return true;
		}

		return false;
	}

	template <typename t> static t ReadNumber(string ErrorMessage = "Invalid Number, Enter again\n")
	{
		t Number;
		while (!(cin >> Number)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}


	template <typename t> static t ReadNumberBetween(t From, t To, string ErrorMessage = "Number is not within range, Enter again:\n")
	{
		t Number = ReadNumber<t>();

		while (!IsNumberBetween<t>(Number, From, To))
		{
			cout << ErrorMessage;
			Number = ReadNumber<t>();
		}
		return Number;
	}

	static bool IsValidDate(clsDate Date) {
		return clsDate::IsValidDate(Date);
	}

	static string ReadString() {
		string S1;
		getline(cin >> ws, S1);
		return S1;
	}


























	//static bool IsNumberBetween(char Number, char From, char To) {

	//	return Number >= From && Number <= To;

	//}
	//static bool IsNumberBetween(int Number, int From, int To) {
	//	
	//	return Number >= From && Number <= To;
	//
	//}
	//static bool IsNumberBetween(long Number, long From, long To) {

	//	return Number >= From && Number <= To;

	//}
	//static bool IsNumberBetween(long long Number, long long From, long long To) {

	//	return Number >= From && Number <= To;

	//}
	//static bool IsNumberBetween(float Number, float From, float To) {

	//	return Number >= From && Number <= To;

	//}
	//static bool IsNumberBetween(double Number, double From, double To) {

	//	return Number >= From && Number <= To;

	//}

	//static bool IsDateBetween(clsDate Date, clsDate Date1, clsDate Date2) {

	//	return clsDate::IsDate1AfterDate2(Date, Date1) && clsDate::IsDate1BeforeDate2(Date, Date2)
	//		|| clsDate::IsDate1SameAsDate2(Date,Date1) || clsDate::IsDate1SameAsDate2(Date,Date2)
	//		|| clsDate::IsDate1BeforeDate2(Date, Date1) && clsDate::IsDate1AfterDate2(Date, Date2);

	//}

	//static bool IsANumber(string Number) {

	//	for (char c : Number) {
	//		if (!isdigit(c)) {
	//			
	//			return false;

	//		}

	//	}

	//	return true;
	//}

	//static int ReadIntNumber(string Message) {

	//	
	//	string Number;

	//	cout << "Please Enter a Number:\n";
	//	getline(cin>>ws,Number);

	//	while (!IsANumber(Number)) {

	//		cout << Message << endl;
	//		getline(cin >> ws, Number);
	//	}

	//	return stoi(Number);
	//}
	//static int ReadIntNumberBetween(int From, int To, string Message) {
	//	
	//	
	//	int Number = ReadIntNumber("Invalid Number, Enter again:\n");
	//	while (!IsNumberBetween(int(Number),int(From),int(To))) {

	//		cout << Message << endl;

	//		int Number = ReadIntNumber("Invalid Number, Enter again:\n");

	//	}

	//	return Number;

	//}

	//static double ReadDblNumber(string Message) {


	//	string Number;

	//	cout << "Please Enter a Number:\n";
	//	getline(cin >> ws, Number);

	//	while (!IsANumber(Number)) {

	//		cout << Message << endl;
	//		getline(cin >> ws, Number);
	//	}

	//	return stod(Number);
	//}
	//static double ReadDblNumberBetween(double From, double To, string Message) {


	//	int Number = ReadDblNumber("Invalid Number, Enter again:\n");

	//	while (!IsNumberBetween(double(Number), double(From), double(To))) {

	//		cout << Message << endl;

	//		int Number = ReadDblNumber("Invalid Number, Enter again:\n");

	//	}
	//	
	//	return Number;

	//}

	//static bool IsValidDate(clsDate Date) {
	//	return clsDate::IsValidDate(Date);
	//}


};
