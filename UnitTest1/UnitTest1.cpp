#include "pch.h"
#include "CppUnitTest.h"
#include <string>
#include "../lab5.1H/Exceptions.h"
#include "../lab5.1H/DigitString.h"
#include "../lab5.1H/FractionPub.h"
#include "../lab5.1H/FractionPriv.h"
#include "../lab5.1H/DigitString.cpp"
#include "../lab5.1H/FractionPub.cpp"
#include "../lab5.1H/FractionPriv.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTestLab3
{
	TEST_CLASS(UnitTestLab3)
	{
	public:

		TEST_METHOD(TestMethod_DigitString_Arithmetic)
		{
			DigitString a("150");
			DigitString b("45");

			// Перевірка додавання
			DigitString sum = a + b;
			Assert::AreEqual(string("195"), static_cast<string>(sum));

			// Перевірка віднімання
			DigitString diff = a - b;
			Assert::AreEqual(string("105"), static_cast<string>(diff));

			// Перевірка множення
			DigitString prod = a * b;
			Assert::AreEqual(string("6750"), static_cast<string>(prod));
		}

		TEST_METHOD(TestMethod_FractionPub_CarryAndBorrow)
		{
			// Перевірка переповнення дробової частини (Carry)
			// 8000 + 4000 = 12000 -> 1 ціла і 2000 дробова
			FractionPub f1("2", 8000);
			FractionPub f2("1", 4000);
			FractionPub sum = f1 + f2;
			Assert::AreEqual(string("4.2000"), static_cast<string>(sum));

			// Перевірка позичання з цілої частини (Borrow)
			// 5.1000 - 2.8000 = 2.3000
			FractionPub f3("5", 1000);
			FractionPub f4("2", 8000);
			FractionPub diff = f3 - f4;
			Assert::AreEqual(string("2.3000"), static_cast<string>(diff));
		}

		TEST_METHOD(TestMethod_FractionPriv_WrapperMethods)
		{
			// Перевірка методів доступу, оскільки DigitString прихований
			FractionPriv p("10", 500);

			Assert::AreEqual(string("10"), p.GetIntPart());
			Assert::AreEqual((unsigned short)500, p.GetFracPart());

			p.SetIntPart("99");
			p.SetFracPart(1234);

			Assert::AreEqual(string("99.1234"), static_cast<string>(p));
		}

		TEST_METHOD(TestMethod_Exception_InvalidArgument)
		{
			// Перехоплення за посиланням (стандартний виняток)
			auto func = [] {
				DigitString bad("123abc45");
				};
			Assert::ExpectException<std::invalid_argument>(func);
		}

		TEST_METHOD(TestMethod_Exception_DivisionByZero)
		{
			// Перехоплення за значенням (нащадок стандартного)
			auto func = [] {
				FractionPub f1("15", 5000);
				FractionPub f2("0", 0);
				FractionPub res = f1 / f2;
				};
			Assert::ExpectException<DivisionByZeroException>(func);
		}

		TEST_METHOD(TestMethod_Exception_FracBounds)
		{
			// Перехоплення за вказівником (власний виняток)
			// Оскільки Assert::ExpectException не завжди ідеально працює з голими вказівниками,
			// надійніше перевірити це через класичний try-catch
			bool exceptionThrown = false;
			try
			{
				FractionPub f1("10", 15000); // 15000 > 9999
			}
			catch (FracBoundsException* e)
			{
				exceptionThrown = true;
				// Перевіряємо, чи правильне повідомлення
				Assert::AreEqual(string("Дробова частина перевищує допустимий ліміт FRAC_BASE у FractionPub!"), e->GetMessage());
				delete e; // Уникаємо витоку пам'яті
			}
			catch (...)
			{
				Assert::Fail(L"Зловлено неправильний тип винятку!");
			}

			Assert::IsTrue(exceptionThrown, L"Виняток FracBoundsException не був згенерований!");
		}

		TEST_METHOD(TestMethod_Comparisons)
		{
			FractionPub f1("5", 5000);
			FractionPub f2("5", 5000);
			FractionPub f3("5", 5001);

			Assert::IsTrue(f1 == f2);
			Assert::IsTrue(f3 > f1);
			Assert::IsFalse(f1 > f3);
			Assert::IsTrue(f1 < f3);
			Assert::IsTrue(f1 != f3);
		}
	};
}