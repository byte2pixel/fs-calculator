#include "wx/wx.h"
#include "CppUnitTest.h"
#include "../Calculator/CalculatorProcessor.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace CalculatorTests
{
	TEST_CLASS(CalculatorTests)
	{
	public:
		
		TEST_METHOD(CaculatorProcessor_Test1)
		{
			CalculatorProcessor::GetInstance()->SetEquation("3 + 5");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("8", result, L"3 + 5 should equal 8", LINE_INFO());
		}

		TEST_METHOD(CalculatorProcessor_Test_Error1)
		{
			CalculatorProcessor::GetInstance()->SetEquation("3 / 0");
			const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression();
			Assert::AreEqual("Error", result, L"3 / 0 should return an error", LINE_INFO());
		}
	};
}
