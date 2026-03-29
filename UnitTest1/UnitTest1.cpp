#include "pch.h"
#define _CRT_SECURE_NO_WARNINGS
#include "CppUnitTest.h"
#include "../lab10.4/lab10.4.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			char result[100];
			GetTriangleType(0, 0, 0, 3, 4, 0, result);
			Assert::AreEqual(0, strcmp("Прямокутний", result));
		}

		TEST_METHOD(TestIsoscelesRightTriangle)
		{
			char result[100];
			GetTriangleType(0, 0, 0, 2, 2, 0, result);
			Assert::AreEqual(0, strcmp("Прямокутний_рівнобедрений", result));
		
		}
	};
}
