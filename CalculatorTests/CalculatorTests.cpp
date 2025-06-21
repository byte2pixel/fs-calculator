#include "wx/wx.h"
#include "CppUnitTest.h"
#include "../Calculator/CalculatorProcessor.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace CalculatorTests
{
	TEST_CLASS(CalculatorTests)
	{
	public:
		// Unary RADIANS tests
		TEST_METHOD(CaculatorProcessor_Unary_SIN_RAD_5)
		{
			CalculatorProcessor::GetInstance()->SetEquation("5 SIN");
			CalculatorProcessor::SetIsRadians(true);
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-0.958924", result, L"RAD: 5 SIN should equal -0.958924", LINE_INFO());
		}

		TEST_METHOD(CaculatorProcessor_Unary_COS_RAD_Negative8)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-8 COS");
			CalculatorProcessor::SetIsRadians(true);
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-0.1455", result, L"RAD: -8 COS should equal -0.1455", LINE_INFO());
		}

		TEST_METHOD(CaculatorProcessor_Unary_TAN_RAD_7d25)
		{
			CalculatorProcessor::GetInstance()->SetEquation("7.25 TAN");
			CalculatorProcessor::SetIsRadians(true);
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("1.44928", result, L"RAD: 7.25 TAN should equal 1.44928", LINE_INFO());
		}

		// Unary DEGREES tests
		TEST_METHOD(CaculatorProcessor_Unary_SIN_DEG_32)
		{
			CalculatorProcessor::GetInstance()->SetEquation("32 SIN");
			CalculatorProcessor::SetIsRadians(false);
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("0.529919", result, L"DEG: 32 SIN should equal 0.529919", LINE_INFO());
		}
		TEST_METHOD(CaculatorProcessor_Unary_COS_DEG_60d02)
		{
			CalculatorProcessor::GetInstance()->SetEquation("60.02 COS");
			CalculatorProcessor::SetIsRadians(false);
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("0.499698", result, L"DEG: 60.02 COS should equal 0.499698", LINE_INFO());
		}
		TEST_METHOD(CaculatorProcessor_Unary_TAN_DEG_45)
		{
			CalculatorProcessor::GetInstance()->SetEquation("45 TAN");
			CalculatorProcessor::SetIsRadians(false);
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("1", result, L"DEG: 45 TAN should equal 1", LINE_INFO());
		}

		// Negate Tests
		TEST_METHOD(CalculatorProcessor_Negate_5)
		{
			CalculatorProcessor::GetInstance()->SetEquation("5 +/-");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-5", result, L"Negating 5 should return -5", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Negate_Negative9d001)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-9.001 +/-");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("9.001", result, L"Negating -9.001 should return 9.001", LINE_INFO());
		}

		TEST_METHOD(CalculatorProcessor_Negate_0)
		{
			CalculatorProcessor::GetInstance()->SetEquation("0 +/-");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("0", result, L"Negating 0 should return 0", LINE_INFO());
		}

		TEST_METHOD(CalculatorProcessor_Test_Error1)
		{
			CalculatorProcessor::GetInstance()->SetEquation("3 / 0");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("Error", result, L"3 / 0 should return an error", LINE_INFO());
		}

		// Operator % tests
		TEST_METHOD(CalculatorProcessor_Modulus_10_3)
		{
			CalculatorProcessor::GetInstance()->SetEquation("10 % 3");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("1", result, L"10 % 3 should equal 1", LINE_INFO());
		}

		TEST_METHOD(CalculatorProcessor_Modulus_Negative_10_3)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-10 % 3");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("2", result, L"-10 % 3 should equal 2", LINE_INFO());
		}

		TEST_METHOD(CalculatorProcessor_Modulus_10_Negative_3)
		{
			CalculatorProcessor::GetInstance()->SetEquation("10 % -3");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-2", result, L"10 % -3 should equal -2", LINE_INFO());
		}

		TEST_METHOD(CalculatorProcessor_Modulus_Negative_10_Negative_3)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-10 % -3");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-1", result, L"-10 % -3 should equal -1", LINE_INFO());
		}

		// Operator / tests
		TEST_METHOD(CalculatorProcessor_Divide_100d89_2d02)
		{
			CalculatorProcessor::GetInstance()->SetEquation("100.89 / 2.02");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("49.9455", result, L"100.89 / 2.02 should equal 49.9455", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Divide_Negative_202_2d5)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-202 / 2.5");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-80.8", result, L"-202 / 2.5 should equal -80.8", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Divide_5_Negative_5)
		{
			CalculatorProcessor::GetInstance()->SetEquation("5 / -5");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-1", result, L"5 / -5 should equal -1", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Divide_Negative_5_Negative_5)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-5 / -5");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("1", result, L"-5 / -5 should equal 1", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Divide_0_5)
		{
			CalculatorProcessor::GetInstance()->SetEquation("0 / 5");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("0", result, L"0 / 5 should equal 0", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Divide_5_0)
		{
			CalculatorProcessor::GetInstance()->SetEquation("5 / 0");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("Error", result, L"5 / 0 should return an error", LINE_INFO());
		}

		// Operator * tests
		TEST_METHOD(CalculatorProcessor_Multiply_5d25_3d75)
		{
			CalculatorProcessor::GetInstance()->SetEquation("5.25 * 3.75");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("19.6875", result, L"5.25 * 3.75 should equal 19.6875", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Multiply_Negative_5d25_3d75)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-5.25 * 3.75");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-19.6875", result, L"-5.25 * 3.75 should equal -19.6875", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Multiply_5d25_Negative_3d75)
		{
			CalculatorProcessor::GetInstance()->SetEquation("5.25 * -3.75");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-19.6875", result, L"5.25 * -3.75 should equal -19.6875", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Multiply_Negative_5d25_Negative_3d75)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-5.25 * -3.75");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("19.6875", result, L"-5.25 * -3.75 should equal 19.6875", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Multiply_0_5)
		{
			CalculatorProcessor::GetInstance()->SetEquation("0 * 5");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("0", result, L"0 * 5 should equal 0", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Multiply_5_0)
		{
			CalculatorProcessor::GetInstance()->SetEquation("5 * 0");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("0", result, L"5 * 0 should equal 0", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Multiply_0_0)
		{
			CalculatorProcessor::GetInstance()->SetEquation("0 * 0");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("0", result, L"0 * 0 should equal 0", LINE_INFO());
		}

		// Operator + tests
		TEST_METHOD(CalculatorProcessor_Add_12d33_13d025)
		{
			CalculatorProcessor::GetInstance()->SetEquation("12.33 + 13.025");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("25.355", result, L"12.33 + 13.025 should equal 25.335", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Add_Negative_12d33_13d025)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-12.33 + 13.025");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("0.695", result, L"-12.33 + 13.025 should equal 0.695", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Add_12d33_Negative_13d025)
		{
			CalculatorProcessor::GetInstance()->SetEquation("12.33 + -13.025");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-0.695", result, L"12.33 + -13.025 should equal -0.695", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Add_Negative_12d33_Negative_13d025)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-12.33 + -13.025");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-25.355", result, L"-12.33 + -13.025 should equal -25.355", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Add_0_5)
		{
			CalculatorProcessor::GetInstance()->SetEquation("0 + 53");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("53", result, L"0 + 53 should equal 53", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Add_5_0)
		{
			CalculatorProcessor::GetInstance()->SetEquation("48 + 0");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("48", result, L"48 + 0 should equal 48", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Add_0_0)
		{
			CalculatorProcessor::GetInstance()->SetEquation("0 + 0");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("0", result, L"0 + 0 should equal 0", LINE_INFO());
		}

		// Operator - tests
		TEST_METHOD(CalculatorProcessor_Subtract_12d33_13d025)
		{
			CalculatorProcessor::GetInstance()->SetEquation("12.33 - 13.025");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-0.695", result, L"12.33 - 13.025 should equal -0.695", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Subtract_Negative_12d33_13d025)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-12.33 - 13.025");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-25.355", result, L"-12.33 - 13.025 should equal -25.355", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Subtract_12d33_Negative_13d025)
		{
			CalculatorProcessor::GetInstance()->SetEquation("12.33 - -13.025");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("25.355", result, L"12.33 - -13.025 should equal 25.355", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Subtract_Negative_12d33_Negative_13d025)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-12.33 - -13.025");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("0.695", result, L"-12.33 - -13.025 should equal 0.695", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Subtract_0_5)
		{
			CalculatorProcessor::GetInstance()->SetEquation("0 - 53");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-53", result, L"0 - 53 should equal -53", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Subtract_5_0)
		{
			CalculatorProcessor::GetInstance()->SetEquation("48 - 0");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("48", result, L"48 - 0 should equal 48", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_Subtract_0_0)
		{
			CalculatorProcessor::GetInstance()->SetEquation("0 - 0");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("0", result, L"0 - 0 should equal 0", LINE_INFO());
		}

		// Order of Operations tests
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Add_Multiply)
		{
			CalculatorProcessor::GetInstance()->SetEquation("2 + 3 * 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("14", result, L"2 + 3 * 4 should equal 14", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Add_Negative_Multiply)
		{
			CalculatorProcessor::GetInstance()->SetEquation("2 + -3 * 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-10", result, L"2 + -3 * 4 should equal -10", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Negative2_Add_Multiply)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-2 + 3 * 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("10", result, L"-2 + 3 * 4 should equal 10", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Negative2_Add_NegativeMultiply)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-2 + -3 * 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-14", result, L"-2 + -3 * 4 should equal -14", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Multiply_Add)
		{
			CalculatorProcessor::GetInstance()->SetEquation("2 * 3 + 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("10", result, L"2 * 3 + 4 should equal 10", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Multiply_Negative_Add)
		{
			CalculatorProcessor::GetInstance()->SetEquation("2 * -3 + 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-2", result, L"2 * -3 + 4 should equal -2", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Negative2_Multiply_Add)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-2 * 3 + 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-2", result, L"-2 * 3 + 4 should equal -2", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Negative2_Multiply_NegativeAdd)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-2 * -3 + 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("10", result, L"-2 * -3 + 4 should equal 10", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Multiply_Divide)
		{
			CalculatorProcessor::GetInstance()->SetEquation("2 * 3 / 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("1.5", result, L"2 * 3 / 4 should equal 1.5", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Multiply_Negative_Divide)
		{
			CalculatorProcessor::GetInstance()->SetEquation("2 * -3 / 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-1.5", result, L"2 * -3 / 4 should equal -1.5", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Negative2_Multiply_Divide)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-2 * 3 / 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-1.5", result, L"-2 * 3 / 4 should equal -1.5", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Negative2_Multiply_NegativeDivide)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-2 * -3 / 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("1.5", result, L"-2 * -3 / 4 should equal 1.5", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Divide_Add)
		{
			CalculatorProcessor::GetInstance()->SetEquation("2 / 3 + 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("4.66667", result, L"2 / 3 + 4 should equal 4.66667", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Divide_Negative_Add)
		{
			CalculatorProcessor::GetInstance()->SetEquation("2 / -3 + 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("3.33333", result, L"2 / -3 + 4 should equal 3.33333", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Negative2_Divide_Add)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-2 / 3 + 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("3.33333", result, L"-2 / 3 + 4 should equal 3.33333", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Negative2_Divide_NegativeAdd)
		{
			CalculatorProcessor::GetInstance()->SetEquation("-2 / -3 + 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("4.66667", result, L"-2 / -3 + 4 should equal 4.66667", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_OrderOfOperations_Divide_Multiply)
		{
			CalculatorProcessor::GetInstance()->SetEquation("2 / 3 * 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("2.66667", result, L"2 / 3 * 4 should equal 2.66667", LINE_INFO());
		}

		// random long expression tests
		TEST_METHOD(CalculatorProcessor_LongExpression_1)
		{
			CalculatorProcessor::GetInstance()->SetEquation("2 + 3 * 4 - 5 / 2 + 6 * 7 - 8 / 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("51.5", result, L"Long 1 expression should equal 51.5", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_LongExpression_2)
		{
			CalculatorProcessor::GetInstance()->SetEquation("10 * 2 + 3 - 4 / 2 + 5 * 6 - 7 / 1");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("44", result, L"Long 2 expression should equal 44", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_LongExpression_3)
		{
			CalculatorProcessor::GetInstance()->SetEquation("100 / 2 + 3 * 4 - 5 + 6 * 7 - 8 / 4");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("97", result, L"Long 3 expression should equal 97", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_LongExpression_4)
		{
			CalculatorProcessor::GetInstance()->SetEquation("50 * 2 - 3 + 4 / 2 + 5 * 6 - 7 / 1");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("122", result, L"Long 4 expression should equal 122", LINE_INFO());
		}

		// long expression with sin, cos, tan tests
		TEST_METHOD(CalculatorProcessor_LongExpression_Sin_Cos_Tan_RAD_1)
		{
			CalculatorProcessor::GetInstance()->SetEquation("5 SIN + 10 COS - 15 TAN");
			CalculatorProcessor::SetIsRadians(true);
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-0.942002", result, L"RAD: Long expression 1 with sin, cos, tan should equal -0.942002", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_LongExpression_Sin_Cos_Tan_RAD_2)
		{
			CalculatorProcessor::GetInstance()->SetEquation("30 SIN + 45 COS - 60 TAN / 2 * 4 + -1 - 3");
			CalculatorProcessor::SetIsRadians(true);
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-5.10279", result, L"RAD: Long expression 2 with sin, cos, tan should equal -5.10279", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_LongExpression_Sin_Cos_Tan_RAD_3)
		{
			CalculatorProcessor::GetInstance()->SetEquation("2 + 4 - 3 * -1 + 30 SIN + 45 COS - 60 TAN");
			CalculatorProcessor::SetIsRadians(true);
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("8.21725", result, L"RAD: Long expression 3 with sin, cos, tan should equal 8.21725", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_LongExpression_Sin_Cos_Tan_DEG_1)
		{
			CalculatorProcessor::GetInstance()->SetEquation("5 SIN + 10 COS - 15 TAN");
			CalculatorProcessor::SetIsRadians(false);
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("0.804014", result, L"DEG: Long expression 1 with sin, cos, tan should equal 0.804014", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_LongExpression_Sin_Cos_Tan_DEG_2)
		{
			CalculatorProcessor::GetInstance()->SetEquation("30 SIN + 45 COS - 60 TAN / 2 * 4 + -1 - 3");
			CalculatorProcessor::SetIsRadians(false);
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("-6.25699", result, L"DEG: Long expression 2 with sin, cos, tan should equal -6.25699", LINE_INFO());
		}
		TEST_METHOD(CalculatorProcessor_LongExpression_Sin_Cos_Tan_DEG_3)
		{
			CalculatorProcessor::GetInstance()->SetEquation("2 + 4 - 3 * -1 + 30 SIN + 45 COS - 60 TAN");
			CalculatorProcessor::SetIsRadians(false);
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("8.47506", result, L"DEG: Long expression 3 with sin, cos, tan should equal 8.47506", LINE_INFO());
		}
	};
}
