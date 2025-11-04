#include "pch.h"
#include <iostream>
#include "CppUnitTest.h"
#include "D:\Кал\ОІПЗ\ОІПЗ\Zad1Lab1.cpp"
#include "D:\Кал\ОІПЗ\ОІПЗ\Zad2Lab1.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(calculate_Tests)
	{
	public:
		
		TEST_METHOD(calculate_get1and3_0returned) 
		{
			int x = 1;
			int n = 3;
			double  expected = 0;

			double  actual = calculateForOneX(x, n);

			Assert::AreEqual(expected, actual);
		}
	public:
		TEST_METHOD(calculate_get2and4_excpected_returned) 
		{
			
			int x = 2;
			int n = 4;
			double  expected = -1;

			double  actual = calculateForOneX(x, n);

			Assert::AreEqual(expected, actual);

		}
	};
	TEST_CLASS(checkValidParams_Tests) 
	{
    public:
		TEST_METHOD(checkValidParams_exceptionNotTrown) 
		{
			int n = 5;
			double a = 1;
			double b = 5;
			double h = 1;
			try 
			{
				checkValidParams(n, a, b ,h);
				Assert::IsTrue(true);
			}
			catch(...)
			{
				Assert::Fail();
			}
		}
	public:
		TEST_METHOD(checkValidParams_N_exceptionThrown)
		{
			int n = 1;
			double a = 1;
			double b = 5;
			double h = 1;
			try {
				checkValidParams(n, a, b, h);
				Assert::Fail();
			}
			catch (...) {
				Assert::IsTrue(true);
			}
		}
	public:
		TEST_METHOD(checkValidParams_H_exceptionThrown)
		{
			int n = 4;
			double a = 1;
			double b = 5;
			double h = 0;
			try {
				checkValidParams(n, a, b, h);
				Assert::Fail();
			}
			catch (...) {
				Assert::IsTrue(true);
			}
		}
	public:
		TEST_METHOD(checkValidParams_Interval_exceptionThrown)
		{
			int n = 3;
			double a = 1; // тут типу пправильно(хоча повинно бути exceptionThrown), але для тесту зробив так шоб результат конкректно тесту був не правильний, тобто інтервал правильний а не неправильний
			double b = 5;
			double h = 3;
			try {
				checkValidParams(n, a, b, h);
				Assert::Fail();
			}
			catch (...) {
				Assert::IsTrue(true);
			}
		}
	};
	TEST_CLASS(checkOpenFile)
	{
		TEST_METHOD(checkOpenFile_exceptinNotThrown) {
			ofstream fout;
			try {
				fout.open("lab2Zad2.txt");
				checkOpenFile(fout);
				Assert::IsTrue(true);
			}
			catch (...) {
				Assert::Fail();
			}
		}
	};
 
}
