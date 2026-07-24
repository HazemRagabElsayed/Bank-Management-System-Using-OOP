#pragma warning(disable : 4996)
#pragma once

#include<iostream>
#include<string>
#include "clsString.h"
#include <iomanip>



using namespace std;

class clsDate
{

private:

	static void ShowHorizontalSeparator(char Separator, short Number)
	{
		for (int i = 0; i < Number; i++) {
			cout << Separator;
		}
		cout << endl << endl;
	}

	short _Day = 1;
	short _Month = 1;
	short _Year = 1900;

public:

	clsDate()
	{
		time_t t = time(0);
		tm* now = localtime(&t);
		_Day = now->tm_mday;
		_Month = now->tm_mon + 1;
		_Year = now->tm_year + 1900;
	}

	clsDate(short Day, short Month, short Year)
	{

		_Day = Day;
		_Month = Month;
		_Year = Year;

	}

	clsDate(short DateOrderInYear, short Year)
	{
		//This will construct a date by date order in year
		clsDate Date1 = GetDateFromDayOrderInYear(DateOrderInYear, Year);
		_Day = Date1._Day;
		_Month = Date1._Month;
		_Year = Date1._Year;
	}
	
	clsDate(string sDate)
	{

		vector <string> vDate;
		vDate = clsString::Split(sDate, "/");

		_Day = stoi(vDate[0]);
		_Month = stoi(vDate[1]);
		_Year = stoi(vDate[2]);

	}

	void SetDay(short Day) {
		_Day = Day;
	}

	short GetDay() {
		return _Day;
	}
	__declspec(property(get = GetDay, put = SetDay)) short Day;

	void SetMonth(short Month) {
		_Month = Month;
	}

	short GetMonth() {
		return _Month;
	}
	__declspec(property(get = GetMonth, put = SetMonth)) short Month;


	void SetYear(short Year) {
		_Year = Year;
	}

	short GetYear() {
		return _Year;
	}
	__declspec(property(get = GetYear, put = SetYear)) short Year;

	void Print()
	{
		cout << DateToString() << endl;
	}

	static clsDate GetSystemDate()
	{
		//system date
		time_t t = time(0);
		tm* now = localtime(&t);

		short Day, Month, Year;

		Year = now->tm_year + 1900;
		Month = now->tm_mon + 1;
		Day = now->tm_mday;

		return clsDate(Day, Month, Year);
	}

	//static string GetSystemDateTime() {
	//
	//	time_t t = time(0);
	//	tm* now = localtime(&t);
	//
	//	return DateToString(GetSystemDate()) + " - " + to_string(now->tm_hour) + ":" + to_string(now->tm_min) + ":" + to_string(now->tm_sec);
	//}
	static string GetSystemDateTimeString()
	{
		//system datetime string
		time_t t = time(0);
		tm* now = localtime(&t);

		short Day, Month, Year, Hour, Minute, Second;

		Year = now->tm_year + 1900;
		Month = now->tm_mon + 1;
		Day = now->tm_mday;
		Hour = now->tm_hour;
		Minute = now->tm_min;
		Second = now->tm_sec;

		return (to_string(Day) + "/" + to_string(Month) + "/"
			+ to_string(Year) + " - "
			+ to_string(Hour) + ":" + to_string(Minute)
			+ ":" + to_string(Second));

	}

	static bool IsLeapYear(short Year) {
		return (!(Year % 4) && (Year % 100)) || !(Year % 400);
	}
	bool IsLeapYear() {

		return IsLeapYear(_Year);

	}

	static short NumberOfDaysInMonth(short Year, short Month) {

		return (Month <= 12 && Month >= 1) *
			(
				(2 == Month) * (IsLeapYear(Year) + 28)
				+ ((Month < 8 && Month % 2) || (Month > 7 && Month % 2 == 0)) * 31
				+ (Month > 3 && Month < 8 && !(Month % 2) || Month % 2 && Month > 8) * 30

				);
	}
	short NumberOfDaysInMonth() {

		return NumberOfDaysInMonth(_Year, _Month);

	}

	static clsDate GetDateFromDayOrderInYear(short DayOrderInYear, short Year) {


		short MonthDays = 0;
		short RemainingDays = DayOrderInYear;


		clsDate Date;
		Date._Month = 1;
		Date._Year = Year;


		while (true)
		{

			MonthDays = NumberOfDaysInMonth(Year, Date._Month);


			if (RemainingDays > MonthDays) {
				Date._Month++;
				RemainingDays -= MonthDays;
			}
			else {
				Date._Day = RemainingDays;
				break;
			}


		}
		return Date;

	}
	void GetDateFromDayOrderInYear(short DayOrderInYear) {

		*this = GetDateFromDayOrderInYear(DayOrderInYear, _Year);

	}

	static short NumberOfDaysInYear(short Year) {
		return IsLeapYear(Year) + 365;
	}
	short NumberOfDaysInYear() {

		return NumberOfDaysInYear(_Year);

	}

	static short NumberOfHoursInYear(short Year) {
		return NumberOfDaysInYear(Year) * 24;
	}
	short NumberOfHoursInYear() {

		return  NumberOfHoursInYear(_Year);

	}

	static int NumberOfMinutesInYear(short Year) {
		return NumberOfHoursInYear(Year) * 60;
	}
	int NumberOfMinutes() {

		return NumberOfMinutesInYear(_Year);

	}

	static long long NumberOfSecondsInYear(short Year) {
		return NumberOfMinutesInYear(Year) * 60;
	}
	long long NumberOfSecondsInYear() {

		return NumberOfSecondsInYear(_Year);

	}

	static short NumberOfHoursInMonth(short Year, short Month) {
		return NumberOfDaysInMonth(Year, Month) * 24;
	}
	short NumberOfHoursInMonth() {

		return NumberOfHoursInMonth(_Year, _Month);

	}

	static int NumberOfMinutesInMonth(short Year, short Month) {
		return NumberOfHoursInMonth(Year, Month) * 60;
	}
	int NumberOfMinutesInMonth() {

		return NumberOfMinutesInMonth(_Year, _Month);

	}

	static long long NumberOfSecondsInMonth(short Year, short Month) {
		return NumberOfMinutesInMonth(Year, Month) * 60;
	}
	long long NumberOfSecondsInMonth() {
		
		return NumberOfSecondsInMonth(_Year, _Month);

	}

	static short DayOfWeekOrder(short Year, short Month, short Day) {
		short a = (14 - Month) / 12;
		short y = Year - a;
		short m = Month - 2 + (12 * a);
		return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
	}

	short DayOfWeekOrder()
	{
		return DayOfWeekOrder(_Year, _Month, _Day);
	}

	static string DayShortName(short DayOfWeekOrder)
	{
		string arrDayNames[] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

		return arrDayNames[DayOfWeekOrder];

	}

	static string DayShortName(short Day, short Month, short Year)
	{

		string arrDayNames[] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

		return arrDayNames[DayOfWeekOrder(Year, Month, Day)];

	}

	string DayShortName()
	{
		return DayShortName(_Day, _Month, _Year);
	}

	static string MonthShortName(short Month) {
		string MonthesNames[12] = { "Jan" ,"Feb",   "Mar"
								  ,"Apr" ,"May",   "June",
								   "July","August","Sep",
								   "Oct" ,"Nov",   "Dec" };
		return MonthesNames[Month - 1];
	}
	string MonthShortName() {

		return MonthShortName(_Month);

	}

	static short NumberOfDaysFromTheBeginningOfTheYear(short Year, short Month, short Day) {

		short DaysOfMonths = 0;
		for (short i = 0; i < Month; i++) {
			DaysOfMonths += NumberOfDaysInMonth(Year, i);
		}
		return DaysOfMonths + Day;
	}
	short NumberOfDaysFromTheBeginningOfTheYear() {

		return NumberOfDaysFromTheBeginningOfTheYear(_Year, _Month, _Day);

	}

	static string ConvertTotalDaysToDate(short Year, short TotalDays) {

		short Month = 1;
		short MonthDays = 0;
		short RemainingDays = TotalDays;

		while (true)
		{
			MonthDays = NumberOfDaysInMonth(Year, Month);
			if (RemainingDays - MonthDays > 0) {
				Month++;
				RemainingDays -= MonthDays;
			}
			else {
				break;
			}
		}


		return to_string(RemainingDays) + "/" + to_string(Month) + "/" + to_string(Year);


	}
	string ConvertTotalDaysToDate(short TotalDays) {

		return ConvertTotalDaysToDate(_Year, TotalDays);

	}

	static void DateAddDays(clsDate& Date, short AddedDays) {


		AddedDays = NumberOfDaysFromTheBeginningOfTheYear(Date._Year, Date._Month, Date._Day) + AddedDays;

		short RemainingMonthDays;

		Date._Month = 1;


		while (true) {
			RemainingMonthDays = NumberOfDaysInMonth(Date._Year, Date._Month);

			if (AddedDays > RemainingMonthDays) {

				AddedDays -= RemainingMonthDays;
				Date._Month++;

				if (Date._Month > 12) {
					Date._Year++;
					Date._Month = 1;

				}

			}
			else {
				Date._Day = AddedDays;
				break;
			}


		}

	}
	void DateAddDays(short AddedDays) {

		DateAddDays(*this, AddedDays);
	
	}

	static long CalculateDifferenceBetweenDates(clsDate clsDate1, clsDate clsDate2, bool IncludEndDay = false) {

		short Days = 0;
		while (true) {
			if (IsDate1BeforeDate2(clsDate1, clsDate2)) {
				Days++;
				IncreaseDateByOneDay(clsDate1);
			}
			else {
				break;
			}
		}
		return IncludEndDay ? ++Days : Days;

	}
	long CalculateDifferenceBetweenDates(clsDate Date2, bool IncludEndDay = false) {

		return CalculateDifferenceBetweenDates(*this, Date2, IncludEndDay);

	}

	static void SwapDates(clsDate& Date1, clsDate& Date2) {

		clsDate Temp = Date1;
		Date1 = Date2;
		Date2 = Temp;

	}
	void SwapDates(clsDate& Date2) {

		SwapDates(*this, Date2);

	}

	static long CalculateDifferenceBetweenDatesSupportingNegative(clsDate clsDate1, clsDate clsDate2, bool IncludEndDay = false) {

		short Days = 0;
		short SwapFlag = 1;

		if (!IsDate1BeforeDate2(clsDate1, clsDate2)) {
			SwapDates(clsDate1, clsDate2);
			SwapFlag = -1;
		}

		while (true) {
			if (IsDate1BeforeDate2(clsDate1, clsDate2)) {
				Days++;
				IncreaseDateByOneDay(clsDate1);
			}
			else {
				break;
			}
		}
		return IncludEndDay ? ++Days * SwapFlag : Days * SwapFlag;


	}
	long CalculateDifferenceBetweenDatesSupportingNegative(clsDate clsDate2, bool IncludEndDay = false) {

		return CalculateDifferenceBetweenDatesSupportingNegative(*this, clsDate2, IncludEndDay);

	}

	static void IncreaseDateByOneDay(clsDate& Date) {

		IsLastDayInMonth(Date) && IsLastMonthInYear(Date) ?
			(Date._Year++, Date._Day = 1, Date._Month = 1) :
			IsLastDayInMonth(Date) ? (Date._Month++, Date._Day = 1) : Date._Day++;

	}
	void IncreaseDateByOneDay() {

		IncreaseDateByOneDay(*this);

	}

	static void IncreaseDateByXDays(short XDays, clsDate& Date) {

		for (short i = 0; i < XDays; i++) {
			IncreaseDateByOneDay(Date);
		}

	}
	void IncreaseDateByXDays(short XDays) {
		IncreaseDateByXDays(XDays,*this);
	}

	static void IncreaseDateByOneWeek(clsDate& Date) {

		for (short i = 0; i < 7; i++) {
			IncreaseDateByOneDay(Date);
		}

	}
	void IncreaseDateByOneWeek() {
		IncreaseDateByOneWeek(*this);
	}

	static void IncreaseDateByXWeeks(short XWeeks, clsDate& Date) {
		for (short i = 0; i < XWeeks; i++) {
			IncreaseDateByOneWeek(Date);
		}
	}
	void IncreaseDateByXWeeks(short XWeeks) {

		IncreaseDateByXWeeks(XWeeks, *this);

	}

	static void IncreaseDateByOneMonth(clsDate& Date) {

		IsLastMonthInYear(Date) ? (Date._Month = 1, Date._Year++) : Date._Month++;

		short NumberofDaysMonth = NumberOfDaysInMonth(Date._Year, Date._Month);

		Date._Day = (Date._Day > NumberofDaysMonth) ? NumberofDaysMonth : Date._Day;

	}
	void IncreaseDateByOneMonth() {

		IncreaseDateByOneMonth(*this);

	}

	static void IncreaseDateByXMonthes(short XMonths, clsDate& Date) {
		for (short i = 0; i < XMonths; i++) {
			IncreaseDateByOneMonth(Date);
		}
	}
	void IncreaseDateByXMonthes(short XMonths) {

		IncreaseDateByXMonthes(XMonths, *this);

	}

	static void IncreaseDateByOneYear(clsDate& Date)
	{

		Date._Year++;

		short NumberofDaysMonth = NumberOfDaysInMonth(Date._Year, Date._Month);

		Date._Day = (Date._Day > NumberofDaysMonth) ? NumberofDaysMonth : Date._Day;
	}
	void IncreaseDateByOneYear() {

		IncreaseDateByOneYear(*this);

	}

	static void IncreaseDateByXYears(short XYears, clsDate& Date) {
		for (short i = 0; i < XYears; i++) {
			IncreaseDateByOneYear(Date);
		}
	}
	void IncreaseDateByXYears(short XYear) {
		IncreaseDateByXYears(XYear, *this);
	}

	static void IncreaseDateByXYearsFaster(short XYears, clsDate& Date)
	{
		Date._Year += XYears;

		short NumberofDaysMonth = NumberOfDaysInMonth(Date._Year, Date._Month);

		Date._Day = (Date._Day > NumberofDaysMonth) ? NumberofDaysMonth : Date._Day;
	}
	void IncreaseDateByXYearsFaster(short XYears) {
		IncreaseDateByXYearsFaster(XYears, *this);
	}

	static void IncreaseDateByOneDecade(clsDate& Date) {

		Date._Year += 10;

		short NumberofDaysMonth = NumberOfDaysInMonth(Date._Year, Date._Month);

		Date._Day = (Date._Day > NumberofDaysMonth) ? NumberofDaysMonth : Date._Day;
	}
	void IncreaseDateByOneDecade() {

		IncreaseDateByOneDecade(*this);

	}

	static void IncreaseDateByXDecades(short XDecades, clsDate& Date) {
		for (short i = 0; i < XDecades; i++) {
			IncreaseDateByOneDecade(Date);
		}
	}
	void IncreaseDateByXDecades(short XDecades) {
		IncreaseDateByXDecades(XDecades, *this);
	}

	static void IncreaseDateByXDecadesFaster(short XDecades, clsDate& Date) {
		Date._Year += 10 * XDecades;

		short NumberofDaysMonth = NumberOfDaysInMonth(Date._Year, Date._Month);

		Date._Day = (Date._Day > NumberofDaysMonth) ? NumberofDaysMonth : Date._Day;
	}
	void IncreaseDateByXDecadesFaster(short XDecades) {
		IncreaseDateByXDecadesFaster(XDecades, *this);
	}

	static void IncreaseDateByOneCentury(clsDate& Date) {
		Date._Year += 100;

		short NumberofDaysMonth = NumberOfDaysInMonth(Date._Year, Date._Month);

		Date._Day = (Date._Day > NumberofDaysMonth) ? NumberofDaysMonth : Date._Day;
	}
	void IncreaseDateByOneCentury() {
		IncreaseDateByOneCentury(*this);
	}

	static void IncreaseDateByOneMillennium(clsDate& Date) {
		Date._Year += 1000;

		short NumberofDaysMonth = NumberOfDaysInMonth(Date._Year, Date._Month);

		Date._Day = (Date._Day > NumberofDaysMonth) ? NumberofDaysMonth : Date._Day;
	}
	void IncreaseDateByOneMillennium() {
		IncreaseDateByOneMillennium(*this);
	}

	static void DecreaseDateByOneDay(clsDate& Date) {

		short NumberOfDaysPrevMonth = NumberOfDaysInMonth(Date._Year, Date._Month - 1);
		Date._Day == 1 && Date._Month == 1 ?
			(Date._Year--, Date._Day = 31, Date._Month = 12) :
			Date._Day == 1 ? (Date._Month--, Date._Day = NumberOfDaysPrevMonth) : Date._Day--;

	}
	void DecreaseDateByOneDay() {

		DecreaseDateByOneDay(*this);

	}

	static void DecreaseDateByXDays(short XDays, clsDate& Date) {

		for (short i = 0; i < XDays; i++) {
			DecreaseDateByOneDay(Date);
		}

	}
	void DecreaseDateByXDays(short XDays) {
		DecreaseDateByXDays(XDays, *this);
	}

	static void DecreaseDateByOneWeek(clsDate& Date) {

		for (short i = 0; i < 7; i++) {
			DecreaseDateByOneDay(Date);
		}

	}
	void DecreaseDateByOneWeek() {
		DecreaseDateByOneWeek(*this);
	}

	static void DecreaseDateByXWeeks(short XWeeks, clsDate& Date) {
		for (short i = 0; i < XWeeks; i++) {
			DecreaseDateByOneWeek(Date);
		}
	}
	void DecreaseDateByXWeeks(short XWeeks) {

		DecreaseDateByXWeeks(XWeeks, *this);

	}

	static void DecreaseDateByOneMonth(clsDate& Date) {

		Date._Month == 1 ? (Date._Month = 12, Date._Year--) : Date._Month--;
		short NumberOfDays = NumberOfDaysInMonth(Date._Year, Date._Month);

		Date._Day = Date._Day > NumberOfDays ? NumberOfDays : Date._Day;

	}
	void DecreaseDateByOneMonth() {

		DecreaseDateByOneMonth(*this);

	}

	static void DecreaseDateByXMonthes(short XMonths, clsDate& Date) {
		for (short i = 0; i < XMonths; i++) {
			DecreaseDateByOneMonth(Date);
		}
	}
	void DecreaseDateByXMonthes(short XMonths) {

		DecreaseDateByXMonthes(XMonths, *this);

	}

	static void DecreaseDateByOneYear(clsDate& Date)
	{

		Date._Year--;

		short NumberofDaysMonth = NumberOfDaysInMonth(Date._Year, Date._Month);

		Date._Day = (Date._Day > NumberofDaysMonth) ? NumberofDaysMonth : Date._Day;
	}
	void DecreaseDateByOneYear() {

		DecreaseDateByOneYear(*this);

	}

	static void DecreaseDateByXYears(short XYears, clsDate& Date) {
		for (short i = 0; i < XYears; i++) {
			DecreaseDateByOneYear(Date);
		}
	}
	void DecreaseDateByXYears(short XYear) {
		DecreaseDateByXYears(XYear, *this);
	}

	static void DecreaseDateByXYearsFaster(short XYears, clsDate& Date)
	{
		Date._Year -= XYears;

		short NumberofDaysMonth = NumberOfDaysInMonth(Date._Year, Date._Month);

		Date._Day = (Date._Day > NumberofDaysMonth) ? NumberofDaysMonth : Date._Day;
	}
	void DecreaseDateByXYearsFaster(short XYears) {
		DecreaseDateByXYearsFaster(XYears, *this);
	}

	static void DecreaseDateByOneDecade(clsDate& Date) {

		Date._Year -= 10;

		short NumberofDaysMonth = NumberOfDaysInMonth(Date._Year, Date._Month);

		Date._Day = (Date._Day > NumberofDaysMonth) ? NumberofDaysMonth : Date._Day;
	}
	void DecreaseDateByOneDecade() {

		DecreaseDateByOneDecade(*this);

	}

	static void DecreaseDateByXDecades(short XDecades, clsDate& Date) {
		for (short i = 0; i < XDecades; i++) {
			DecreaseDateByOneDecade(Date);
		}
	}
	void DecreaseDateByXDecades(short XDecades) {
		DecreaseDateByXDecades(XDecades, *this);
	}

	static void DecreaseDateByXDecadesFaster(short XDecades, clsDate& Date) {
		Date._Year -= 10 * XDecades;

		short NumberofDaysMonth = NumberOfDaysInMonth(Date._Year, Date._Month);

		Date._Day = (Date._Day > NumberofDaysMonth) ? NumberofDaysMonth : Date._Day;
	}
	void DecreaseDateByXDecadesFaster(short XDecades) {
		DecreaseDateByXDecadesFaster(XDecades, *this);
	}

	static void DecreaseDateByOneCentury(clsDate& Date) {
		Date._Year -= 100;

		short NumberofDaysMonth = NumberOfDaysInMonth(Date._Year, Date._Month);

		Date._Day = (Date._Day > NumberofDaysMonth) ? NumberofDaysMonth : Date._Day;
	}
	void DecreaseDateByOneCentury() {
		DecreaseDateByOneCentury(*this);
	}

	static void DecreaseDateByOneMillennium(clsDate& Date) {
		Date._Year -= 1000;

		short NumberofDaysMonth = NumberOfDaysInMonth(Date._Year, Date._Month);

		Date._Day = (Date._Day > NumberofDaysMonth) ? NumberofDaysMonth : Date._Day;
	}
	void DecreaseDateByOneMillennium() {
		DecreaseDateByOneMillennium(*this);
	}

	static clsDate StringToDate(string strDate) {

		vector <string> vDate =
			clsString::Split(strDate, "/");

		clsDate Date =
		{ short(stoi(vDate.at(0))) , short(stoi(vDate.at(1))) , short(stoi(vDate.at(2))) };

		return Date;

	}

	static string DateToString(clsDate Date) {

		return to_string(Date._Day) + "/" + to_string(Date._Month) +
			"/" + to_string(Date._Year);

		//vector <string> vDate;
		//vDate.push_back(to_string(Date._Day));
		//vDate.push_back(to_string(Date._Month));
		//vDate.push_back(to_string(Date._Year));
		//return MyManipulationLib::JoinStrings(vDate, "/");
	}
	string DateToString() {
		return DateToString(*this);
	}

	static string FormatDate(clsDate Date, string Format) {
		string Formatted = "";

		Formatted = clsString::ReplaceWord(
			Format, to_string(Date._Day), "dd");

		Formatted = clsString::ReplaceWord(
			Formatted, to_string(Date._Month), "mm");

		Formatted = clsString::ReplaceWord(
			Formatted, to_string(Date._Year), "yyyy");

		return Formatted;
	}

	string FormatDate(string Format) {
		return FormatDate(*this, Format);
	}


	static short ReadYear() {
		short Year;
		cout << "\nPlease enter a year?";
		cin >> Year;
		return Year;
	}
	static short ReadMonth() {
		short Month;
		cout << "\nPlease enter a month?";
		cin >> Month;
		return Month;
	}
	static short ReadDay() {
		short Day;
		cout << "\nPlease enter a day?";
		cin >> Day;
		return Day;
	}


	static clsDate ReadFullDate() {
		clsDate Date;
		Date._Day = ReadDay();
		Date._Month = ReadMonth();
		Date._Year = ReadYear();
		return Date;

	}

	static short ReadDaysToAdd() {
		short AddedDays;
		cout << "\n How many days to add?";
		cin >> AddedDays;
		return AddedDays;
	}

	static void PrintMonthCalender(short Year, short Month) {

		short FirstDayOrder = DayOfWeekOrder(Year, Month, 1);
		short NumberOfDays = NumberOfDaysInMonth(Year, Month);

		cout << "  ___________________" << MonthShortName(Month) << "_________________" << endl;

		cout << endl << "  ";
		for (short i = 0; i <= 6; i++) {
			cout << left << setw(6) << DayShortName(i);
		}

		cout << endl << "  ";
		short i;
		for (i = 0; i < FirstDayOrder; i++) {
			cout << left << setw(6) << "";
		}

		for (short j = 1; j <= NumberOfDays; j++) {

			cout << left << setw(6) << j;
			if (++i == 7) {
				i = 0;
				cout << endl << "  ";
			}
		}

		cout << endl << "  ";
		ShowHorizontalSeparator('_', 39);


	}
	void PrintMonthCalender(){
		PrintMonthCalender(_Year, _Month);
	}

	static void PrintYearCalender(short Year) {

		cout << "  ";
		ShowHorizontalSeparator('_', 39);

		printf("               Calender - %d               ", Year);

		cout << endl << "  ";
		ShowHorizontalSeparator('_', 39);

		for (short Month = 1; Month <= 12; Month++) {
			PrintMonthCalender(Year, Month);
		}

	}
	void PrintYearCalender() {

		PrintYearCalender(_Year);

	}

	static clsDate ReadDateOfBirth() {
		clsDate DateOfBirth;

		cout << "please enter your date of birth: " << endl;
		DateOfBirth._Day = ReadDay();
		DateOfBirth._Month = ReadMonth();
		DateOfBirth._Year = ReadYear();

		return DateOfBirth;

	}

	static short ReadVacationDays() {
		short VacationDays;
		cout << "\nplease enter vacation days?";
		cin >> VacationDays;
		return VacationDays;
	}

	static bool IsDate1BeforeDate2(clsDate clsDate1, clsDate clsDate2) {
		return long long(clsDate1._Year * 10000 + clsDate1._Month * 1000 + clsDate1._Day)
			< long long(clsDate2._Year * 10000 + clsDate2._Month * 1000 + clsDate2._Day);
	}
	bool IsDate1BeforeDate2(clsDate clsDate2) {
		return IsDate1BeforeDate2(*this, clsDate2);
	}
	static bool IsDate1SameAsDate2(clsDate clsDate1, clsDate clsDate2) {
		return clsDate1._Day == clsDate2._Day && clsDate1._Month == clsDate2._Month && clsDate1._Year == clsDate2._Year;
	}
	bool IsDate1SameAclsDate2(clsDate clsDate2) {
		return IsDate1SameAsDate2(*this, clsDate2);
	}

	static bool IsLastDayInMonth(clsDate Date) {
		return Date._Day / NumberOfDaysInMonth(Date._Year, Date._Month);
	}
	bool IsLastDayInMonth() {
		return IsLastDayInMonth(*this);
	}

	static bool IsLastMonthInYear(clsDate Date) {
		return Date._Month / 12;
	}
	bool IsLastMonthInYear() {
		return IsLastMonthInYear(*this);
	}


	static short DayOfWeekOrder(clsDate& Date) {

		return DayOfWeekOrder(Date._Year, Date._Month, Date._Day);

	}

	static bool IsEndOfWeek(clsDate& Date) {
		return DayOfWeekOrder(Date) == 6;
	}
	bool IsEndOfWeek() {
		return IsEndOfWeek(*this);
	}

	static bool IsWeekEnd(clsDate& Date) {
		short DayOrder = DayOfWeekOrder(Date);
		return DayOrder == 5 || DayOrder == 6;
	}
	bool IsWeekEnd() {
		return IsWeekEnd(*this);
	}

	static bool IsBusinessDay(clsDate& Date) {
		return !IsWeekEnd(Date);
	}
	bool IsBusinessDay() {
		return IsBusinessDay(*this);
	}

	static short DaysUntilTheEndOfWeek(clsDate& Date) {
		return 6 - DayOfWeekOrder(Date);
	}
	short DaysUntilTheEndOfWeek() {
		return DaysUntilTheEndOfWeek(*this);
	}

	static short DaysUntilTheEndOfMonth(clsDate& Date) {
		return NumberOfDaysInMonth(Date._Year, Date._Month) - Date._Day + 1;
	}
	short DaysUntilTheEndOfMonth() {
		return DaysUntilTheEndOfMonth(*this);
	}

	static short DaysUntilTheEndOfYear(clsDate& Date) {

		return
			NumberOfDaysInYear(Date._Year) -
			NumberOfDaysFromTheBeginningOfTheYear
			(Date._Year, Date._Month, Date._Day) + 1;

	}
	short DaysUntilTheEndOfYear() {
		return DaysUntilTheEndOfYear(*this);
	}

	static clsDate CalculateVacationReturnDate(clsDate& DateFrom, short DaysOfVacation) {

		clsDate  ReturnDate = DateFrom;

		while (DaysOfVacation)
		{

			if (IsBusinessDay(ReturnDate)) {
				DaysOfVacation--;
			}


			IncreaseDateByOneDay(ReturnDate);
		}
		return ReturnDate;

	}
	clsDate CalculateVacationReturnDate(short DaysOfVacation) {
		return CalculateVacationReturnDate(*this, DaysOfVacation);
	}

	static bool IsDate1AfterDate2(clsDate clsDate1, clsDate clsDate2) {
		return long long(clsDate1._Year * 10000 + clsDate1._Month * 100 + clsDate1._Day)
			> long long(clsDate2._Year * 10000 + clsDate2._Month * 100 + clsDate2._Day);
	}
	bool IsDate1AfterDate2(clsDate clsDate2) {
		return IsDate1AfterDate2(*this, clsDate2);
	}

	enum EnCompareDate { Before = -1, Equal = 0, After = 1 };

	static EnCompareDate CompareDates(clsDate Date1, clsDate Date2) {

		return
			EnCompareDate
			(
				1 * IsDate1AfterDate2(Date1, Date2)
				+ 0
				- 1 * IsDate1BeforeDate2(Date1, Date2)
			);

	}
	EnCompareDate CompareDates(clsDate Date2) {
		return CompareDates(*this, Date2);
	}

	static	bool IsValidDate(clsDate Date)
	{

		if (Date.Day < 1 || Date.Day>31)
			return false;

		if (Date.Month < 1 || Date.Month>12)
			return false;

		if (Date.Month == 2)
		{
			if (IsLeapYear(Date._Year))
			{
				if (Date.Day > 29)
					return false;
			}
			else
			{
				if (Date.Day > 28)
					return false;
			}
		}

		short DaysInMonth = NumberOfDaysInMonth(Date._Month, Date._Year);

		if (Date._Day > DaysInMonth)
			return false;

		return true;

	}
	bool IsValid()
	{
		return IsValidDate(*this);
	}

	static short CalculateMyAgeInDays(clsDate DateOfBirth)
	{
		return CalculateDifferenceBetweenDates(DateOfBirth, clsDate::GetSystemDate(), true);
	}
	//above no need to have nonstatic function for the object because it does not depend on any data from it.

		//i added this method to calculate business days between 2 days
	static short CalculateBusinessDays(clsDate DateFrom, clsDate DateTo)
	{

		short Days = 0;
		while (IsDate1BeforeDate2(DateFrom, DateTo))
		{
			if (IsBusinessDay(DateFrom))
				Days++;

			IncreaseDateByOneDay(DateFrom);
		}

		return Days;

	}

	static short CalculateVacationDays(clsDate DateFrom, clsDate DateTo)
	{
		/*short Days = 0;
		while (IsDate1BeforeDate2(DateFrom, DateTo))
		{
			if (IsBusinessDay(DateFrom))
				Days++;

			DateFrom = AddOneDay(DateFrom);
		}*/

		return CalculateBusinessDays(DateFrom, DateTo);

	}
	//above method is eough , no need to have method for the object


	 short CalculateVacationDays(clsDate DateTo)
	{
		
		 return CalculateVacationDays(*this, DateTo);
	}


};