#pragma once

#include <iostream>
#include <string>
#include<cstdlib>
#include "clsDate.h"


using namespace std;

class clsUtil
{
public:

    enum enCharType {
        SmallLetter = 1, CapitalLetter = 2,
        Digit = 3, MixChars = 4, SpecialCharacter = 5
    };

    static void Srand() {

        srand(unsigned(time(NULL)));

    }

    static int RandomNumber(int From, int To)
    {
        return rand() % (To - From + 1) + From;
    }
    static char GetRandomCharacter(enCharType character)
    {
        if (MixChars == character) {
            character = enCharType( RandomNumber(SmallLetter, Digit));
        }
        switch (character)
        {
        case enCharType::SmallLetter:
            return RandomNumber(97, 122);
            break;
        case enCharType::CapitalLetter:
            return RandomNumber(65, 90);
            break;
        case enCharType::SpecialCharacter:
            return RandomNumber(33, 47);
            break;
        case enCharType::Digit:
            return RandomNumber(48, 57);
            break;
        default:
            break;
        }
    }
    static string GenerateWord(enCharType chartype, short length) {
        string word = "";

        for (int i = 1; i <= length; i++) {

            word += GetRandomCharacter(chartype);

        }
        return word;
    }
    static string GenerateKey(enCharType chartype) {

        string Key = "";

        Key = GenerateWord(CapitalLetter, 4) + "-";
        Key += GenerateWord(CapitalLetter, 4) + "-";
        Key += GenerateWord(CapitalLetter, 4) + "-";
        Key += GenerateWord(CapitalLetter, 4);

        return Key;
    }
    static void GenerateKeys(int NumberOfKeys, enCharType chartype) {
        for (int i = 1; i <= NumberOfKeys; i++) {
            cout << "Key[" << i << "] : ";
            cout << GenerateKey(chartype) << endl;
        }
    }

    static void Swap(int& A, int& B) {
        int temp = A;
        A = B;
        B = temp;
    }
    static void Swap(string& A, string& B) {
        string temp = A;
        A = B;
        B = temp;
    }
    static void Swap(double& A, double& B) {
        double temp = A;
        A = B;
        B = temp;
    }
    static  void Swap(clsDate& A, clsDate& B)
    {
        clsDate::SwapDates(A, B);

    }
    static  void Swap(char& A, char& B)
    {
        char Temp;

        Temp = A;
        A = B;
        B = Temp;
    }
    static  void Swap(bool& A, bool& B)
    {
        bool Temp;

        Temp = A;
        A = B;
        B = Temp;
    }

    static void Shuffle(int arr[100], short arrlength) {

        for (int i = 0; i < arrlength; i++) {
            Swap(arr[RandomNumber(1, arrlength) - 1], arr[RandomNumber(1, arrlength) - 1]);
        }
    }
    static void FillArrayWithRandomNumbers(int arr[100], short& arrlength, int From, int To) {

        //cout << "\nEnter number of elements of array:\n";
        //cin >> arrlength;

        for (int i = 0; i < arrlength; i++) {

            arr[i] = RandomNumber(From, To);

        }
    }
    static void FillArrayWithRandomWords(string arr[100], short& arrlength, enCharType chartype, short Length) {

        //cout << "\nEnter number of elements of array:\n";
        //cin >> arrlength;

        for (int i = 0; i < arrlength; i++) {

            arr[i] = GenerateWord(chartype,Length);

        }
    }
    static void FillArraywithRandomKeys(string arr[100], int NumberOfKeys, enCharType chartype) {
        for (int i = 0; i < NumberOfKeys; i++) {
            arr[i] = GenerateKey(chartype);
        }
    }

    static string Tabs(short numberoftabs) {

        string tabs = "";
        for (short i = 0; i < numberoftabs; i++) {
            tabs += "\t";
        }
        return tabs;
    }

    static string EncryptText(string Text, short EncryptionKey)
    {
        for (int i = 0; i < Text.length(); i++)
        {
            Text[i] = char((int)Text[i] + EncryptionKey);
        }
        return Text;
    }


    static string DecryptText(string Text, short EncryptionKey)
    {

        for (int i = 0; i < Text.length(); i++)
        {
            Text[i] = char((int)Text[i] - EncryptionKey);
        }
        return Text;
    }

    static string NumberToText(long long Number)
    {

        if (Number == 0)
        {
            return "";
        }

        if (Number >= 1 && Number <= 19)
        {
            string arr[] = { "", "One","Two","Three","Four","Five","Six","Seven",
        "Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen",
          "Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };

            return  arr[Number] + " ";

        }

        if (Number >= 20 && Number <= 99)
        {
            string arr[] = { "","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninety" };
            return  arr[Number / 10] + " " + NumberToText(Number % 10);
        }

        if (Number >= 100 && Number <= 199)
        {
            return  "One Hundred " + NumberToText(Number % 100);
        }

        if (Number >= 200 && Number <= 999)
        {
            return   NumberToText(Number / 100) + "Hundreds " + NumberToText(Number % 100);
        }

        if (Number >= 1000 && Number <= 1999)
        {
            return  "One Thousand " + NumberToText(Number % 1000);
        }

        if (Number >= 2000 && Number <= 999999)
        {
            return   NumberToText(Number / 1000) + "Thousands " + NumberToText(Number % 1000);
        }

        if (Number >= 1000000 && Number <= 1999999)
        {
            return  "One Million " + NumberToText(Number % 1000000);
        }

        if (Number >= 2000000 && Number <= 999999999)
        {
            return   NumberToText(Number / 1000000) + "Millions " + NumberToText(Number % 1000000);
        }

        if (Number >= 1000000000 && Number <= 1999999999)
        {
            return  "One Billion " + NumberToText(Number % 1000000000);
        }
        else
        {
            return   NumberToText(Number / 1000000000) + "Billions " + NumberToText(Number % 1000000000);
        }


    }

    static void NewLineWithoutErasingBuffer() {
        cout << "\n";
    }

    static void NewLineAndEraseBuffer() {
        cout << endl;
    }


};

