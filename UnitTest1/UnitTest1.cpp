#include "pch.h"
#include "CppUnitTest.h"
#include "../lab7_2_rec/lab7_2_rec.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestMethod1)
		{

			int n = 3;
			int** M = new int* [n];
			for (int i = 0; i < n; i++) {
				M[i] = new int[n];
			}

			M[0][0] = 0; M[1][1] = 0; M[2][2] = 0;


			M[0][1] = 10;
			M[0][2] = 100;
			M[1][2] = 20;


			M[1][0] = 50;
			M[2][0] = 5;
			M[2][1] = 60;

			int imaxOut, jmaxOut, maximal;
			int iminOut, jminOut, minimal;
			imaxOut = 0;
			jmaxOut = 1;
			maximal = M[0][1];
			iminOut = 1;
			jminOut = 0;
			minimal = M[1][0];

			FindUpRows(M, n, 0, imaxOut, jmaxOut, maximal);
			FindDownRows(M, n, 1, iminOut, jminOut, minimal);
			change(M, iminOut, imaxOut, jminOut, jmaxOut);


			Assert::AreEqual(100, maximal);
			Assert::AreEqual(5, minimal);


			Assert::AreEqual(0, imaxOut);
			Assert::AreEqual(2, jmaxOut);
			Assert::AreEqual(2, iminOut);
			Assert::AreEqual(0, jminOut);


			Assert::AreEqual(5, M[0][2]);


			Assert::AreEqual(100, M[2][0]);


			for (int i = 0; i < n; i++) {
				delete[] M[i];
			}
			delete[] M;
		}
	};
}