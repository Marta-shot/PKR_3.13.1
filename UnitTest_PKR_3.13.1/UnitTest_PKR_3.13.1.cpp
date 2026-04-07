#include "pch.h"
#include "CppUnitTest.h"
#include "../PKR_3.13.1/PKR_3.13.1.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestPKR3131
{
	TEST_CLASS(UnitTestPKR3131)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
            OpenHashTable testTable(10);
            Student newStudent;
            newStudent.lastName = "Kovalenko";
            newStudent.grades[0] = 95;
            newStudent.grades[1] = 88;
            newStudent.grades[2] = 92;

            
            bool isAdded = addStudent(testTable, newStudent);

            
            bool isAddedAgain = addStudent(testTable, newStudent);

           
            Student foundStudent;
            bool isFound = findStudent(testTable, "Kovalenko", foundStudent);

           
            Assert::IsTrue(isAdded, L"Студент мав успішно додатися до таблиці.");
            Assert::IsFalse(isAddedAgain, L"Функція не повинна дозволяти додавати дублікати прізвищ.");
            Assert::IsTrue(isFound, L"Студент має бути знайдений у таблиці після додавання.");

            
            Assert::AreEqual(string("Kovalenko"), foundStudent.lastName, L"Прізвище не збігається.");
            Assert::AreEqual(95, foundStudent.grades[0], L"Оцінка 1 не збігається.");
            Assert::AreEqual(88, foundStudent.grades[1], L"Оцінка 2 не збігається.");
            Assert::AreEqual(92, foundStudent.grades[2], L"Оцінка 3 не збігається.");
		}
	};
}
