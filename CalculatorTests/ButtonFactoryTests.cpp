#include "wx/wx.h"
#include "CppUnitTest.h"
#include "../Calculator/ButtonFactory.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace ButtonFactoryTests
{
	TEST_CLASS(ButtonFactoryTests)
	{
	public:
		TEST_METHOD_INITIALIZE(MethodSetup)
		{
			ButtonFactory::Reset();
		}

		TEST_METHOD_CLEANUP(MethodCleanup)
		{
			ButtonFactory::Reset();
		}

		TEST_METHOD(TestCreateColumn1Buttons)
		{
			wxFrame* frame = new wxFrame(nullptr, wxID_ANY, "Test Frame", wxDefaultPosition, wxSize(800, 600));
			CalculatorDisplay* display = new CalculatorDisplay(frame, wxID_ANY);
			wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
			ButtonFactory::CreateColumn1Buttons(frame, display, sizer);
			const size_t items = sizer->GetItemCount();
			Assert::AreEqual(static_cast<size_t>(6), items, L"Column 1 should have 6 buttons.");

			// check each button
			const CalcButtonBase* button = ButtonFactory::FindButtonByName("sin");
			Assert::IsNotNull(button, L"Button 'sin' should exist in column 1.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("modulo");
			Assert::IsNotNull(button, L"Button 'modulo' should exist in column 1.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("number_7");
			Assert::IsNotNull(button, L"Button 'number_7' should exist in column 1.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("number_4");
			Assert::IsNotNull(button, L"Button 'number_4' should exist in column 1.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("number_1");
			Assert::IsNotNull(button, L"Button 'number_1' should exist in column 1.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("negate");
			Assert::IsNotNull(button, L"Button 'negate' should exist in column 1.");
			delete frame;
		}

		TEST_METHOD(TestCreateColumn2Buttons)
		{
			wxFrame* frame = new wxFrame(nullptr, wxID_ANY, "Test Frame", wxDefaultPosition, wxSize(800, 600));
			CalculatorDisplay* display = new CalculatorDisplay(frame, wxID_ANY);
			wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
			ButtonFactory::CreateColumn2Buttons(frame, display, sizer);
			const size_t items = sizer->GetItemCount();
			Assert::AreEqual(static_cast<size_t>(6), items, L"Column 2 should have 6 buttons.");

			// check each button
			const CalcButtonBase* button = ButtonFactory::FindButtonByName("cos");
			Assert::IsNotNull(button, L"Button 'cos' should exist in column 2.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("divide");
			Assert::IsNotNull(button, L"Button 'divide' should exist in column 2.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("number_8");
			Assert::IsNotNull(button, L"Button 'number_8' should exist in column 2.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("number_5");
			Assert::IsNotNull(button, L"Button 'number_5' should exist in column 2.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("number_2");
			Assert::IsNotNull(button, L"Button 'number_2' should exist in column 2.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("number_0");
			Assert::IsNotNull(button, L"Button 'number_0' should exist in column 2.");
			delete frame;
		}

		TEST_METHOD(TestCreateColumn3Buttons)
		{
			wxFrame* frame = new wxFrame(nullptr, wxID_ANY, "Test Frame", wxDefaultPosition, wxSize(800, 600));
			CalculatorDisplay* display = new CalculatorDisplay(frame, wxID_ANY);
			wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
			ButtonFactory::CreateColumn3Buttons(frame, display, sizer);
			const size_t items = sizer->GetItemCount();
			Assert::AreEqual(static_cast<size_t>(6), items, L"Column 3 should have 6 buttons.");

			// check each button
			const CalcButtonBase* button = ButtonFactory::FindButtonByName("tan");
			Assert::IsNotNull(button, L"Button 'tan' should exist in column 3.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("multiply");
			Assert::IsNotNull(button, L"Button 'multiply' should exist in column 3.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("number_9");
			Assert::IsNotNull(button, L"Button 'number_9' should exist in column 3.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("number_6");
			Assert::IsNotNull(button, L"Button 'number_6' should exist in column 3.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("number_3");
			Assert::IsNotNull(button, L"Button 'number_3' should exist in column 3.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("decimal");
			Assert::IsNotNull(button, L"Button 'decimal' should exist in column 3.");
			delete frame;
		}

		TEST_METHOD(TestCreateColumn4Buttons)
		{
			wxFrame* frame = new wxFrame(nullptr, wxID_ANY, "Test Frame", wxDefaultPosition, wxSize(800, 600));
			CalculatorDisplay* display = new CalculatorDisplay(frame, wxID_ANY);
			wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
			ButtonFactory::CreateColumn4Buttons(frame, display, sizer);
			const size_t items = sizer->GetItemCount();
			Assert::AreEqual(static_cast<size_t>(5), items, L"Column 4 should have 5 buttons.");
			// check each button
			const CalcButtonBase* button = ButtonFactory::FindButtonByName("clear");
			Assert::IsNotNull(button, L"Button 'clear' should exist in column 4.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("delete");
			Assert::IsNotNull(button, L"Button 'delete' should exist in column 4.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("subtract");
			Assert::IsNotNull(button, L"Button 'subtract' should exist in column 4.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("add");
			Assert::IsNotNull(button, L"Button 'add' should exist in column 4.");
			button = nullptr;
			button = ButtonFactory::FindButtonByName("equal");
			Assert::IsNotNull(button, L"Button 'equal' should exist in column 4.");
			delete frame;
		}

		TEST_METHOD(TestFindButtonByName_Returns_Nullptr_When_Column1_Not_Initialized)
		{
			const CalcButtonBase* button = ButtonFactory::FindButtonByName("sin");
			Assert::IsNull(button, L"Button should be nullptr when column 1 not initialized.");

			wxFrame* frame = new wxFrame(nullptr, wxID_ANY, "Test Frame", wxDefaultPosition, wxSize(800, 600));
			CalculatorDisplay* display = new CalculatorDisplay(frame, wxID_ANY);
			wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
			ButtonFactory::CreateColumn1Buttons(frame, display, sizer);
			button = ButtonFactory::FindButtonByName("sin");
			Assert::IsNotNull(button, L"Button 'sin' should exist after creating column 1 buttons.");
		}

		TEST_METHOD(TestFindButtonByName_Returns_Nullptr_When_Column2_Not_Initialized)
		{
			const CalcButtonBase* button = ButtonFactory::FindButtonByName("cos");
			Assert::IsNull(button, L"Button should be nullptr when column 2 not initialized.");

			wxFrame* frame = new wxFrame(nullptr, wxID_ANY, "Test Frame", wxDefaultPosition, wxSize(800, 600));
			CalculatorDisplay* display = new CalculatorDisplay(frame, wxID_ANY);
			wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
			ButtonFactory::CreateColumn2Buttons(frame, display, sizer);
			button = ButtonFactory::FindButtonByName("cos");
			Assert::IsNotNull(button, L"Button 'cos' should exist after creating column 2 buttons.");
		}

		TEST_METHOD(TestFindButtonByName_Returns_Nullptr_When_Column3_Not_Initialized)
		{
			const CalcButtonBase* button = ButtonFactory::FindButtonByName("tan");
			Assert::IsNull(button, L"Button should be nullptr when column 3 not initialized.");

			wxFrame* frame = new wxFrame(nullptr, wxID_ANY, "Test Frame", wxDefaultPosition, wxSize(800, 600));
			CalculatorDisplay* display = new CalculatorDisplay(frame, wxID_ANY);
			wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
			ButtonFactory::CreateColumn3Buttons(frame, display, sizer);
			button = ButtonFactory::FindButtonByName("tan");
			Assert::IsNotNull(button, L"Button 'tan' should exist after creating column 3 buttons.");
		}

		TEST_METHOD(TestFindButtonByName_Returns_Nullptr_When_Column4_Not_Initialized)
		{
			const CalcButtonBase* button = ButtonFactory::FindButtonByName("clear");
			Assert::IsNull(button, L"Button should be nullptr when column 4 not initialized.");

			wxFrame* frame = new wxFrame(nullptr, wxID_ANY, "Test Frame", wxDefaultPosition, wxSize(800, 600));
			CalculatorDisplay* display = new CalculatorDisplay(frame, wxID_ANY);
			wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
			ButtonFactory::CreateColumn4Buttons(frame, display, sizer);
			button = ButtonFactory::FindButtonByName("clear");
			Assert::IsNotNull(button, L"Button 'clear' should exist after creating column 4 buttons.");
		}

		TEST_METHOD(ButtonFactoryReset_Clears_Buttons)
		{
			const CalcButtonBase* button = ButtonFactory::FindButtonByName("clear");
			Assert::IsNull(button, L"Button should be nullptr when column 4 not initialized.");

			wxFrame* frame = new wxFrame(nullptr, wxID_ANY, "Test Frame", wxDefaultPosition, wxSize(800, 600));
			CalculatorDisplay* display = new CalculatorDisplay(frame, wxID_ANY);
			wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
			ButtonFactory::CreateColumn4Buttons(frame, display, sizer);
			button = ButtonFactory::FindButtonByName("clear");
			Assert::IsNotNull(button, L"Button 'clear' should exist after creating column 4 buttons.");
			ButtonFactory::Reset();
			button = ButtonFactory::FindButtonByName("clear");
			Assert::IsNull(button, L"Button 'clear' should be nullptr after ButtonFactory reset.");
		}

		TEST_METHOD(ButtonFactory_Column1Buttons_HaveCorrect_Metadata)
		{
			wxFrame* frame = new wxFrame(nullptr, wxID_ANY, "Test Frame", wxDefaultPosition, wxSize(800, 600));
			CalculatorDisplay* display = new CalculatorDisplay(frame, wxID_ANY);
			wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
			ButtonFactory::CreateColumn1Buttons(frame, display, sizer);
			// sin
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("sin")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_SIN_ID), Id, L"Button 'sin' should have correct ID.");
				Assert::IsTrue(wxString("SIN") == Label, L"Button 'sin' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::UNARY_OPERATOR == Type, L"Button 'sin' should have correct type.");
			}
			// module
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("modulo")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_MODULO_ID), Id, L"Button 'modulo' should have correct ID.");
				Assert::IsTrue(wxString("%") == Label, L"Button 'modulo' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::BINARY_OPERATOR == Type, L"Button 'modulo' should have correct type.");
			}
			// number_7
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("number_7")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_7_ID), Id, L"Button 'number_7' should have correct ID.");
				Assert::IsTrue(wxString("7") == Label, L"Button 'number_7' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::NUMBER == Type, L"Button 'number_7' should have correct type.");
			}
			// number_4
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("number_4")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_4_ID), Id, L"Button 'number_4' should have correct ID.");
				Assert::IsTrue(wxString("4") == Label, L"Button 'number_4' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::NUMBER == Type, L"Button 'number_4' should have correct type.");
			}
			// number_1
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("number_1")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_1_ID), Id, L"Button 'number_1' should have correct ID.");
				Assert::IsTrue(wxString("1") == Label, L"Button 'number_1' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::NUMBER == Type, L"Button 'number_1' should have correct type.");
			}
			// negate
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("negate")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_NEGATE_ID), Id, L"Button 'negate' should have correct ID.");
				Assert::IsTrue(wxString("+/-") == Label, L"Button 'negate' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::NEGATE == Type, L"Button 'negate' should have correct type.");
			}
		}

		TEST_METHOD(ButtonFactory_Column2Buttons_HaveCorrect_Metadata)
		{
			wxFrame* frame = new wxFrame(nullptr, wxID_ANY, "Test Frame", wxDefaultPosition, wxSize(800, 600));
			CalculatorDisplay* display = new CalculatorDisplay(frame, wxID_ANY);
			wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
			ButtonFactory::CreateColumn2Buttons(frame, display, sizer);
			// cos
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("cos")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_COS_ID), Id, L"Button 'cos' should have correct ID.");
				Assert::IsTrue(wxString("COS") == Label, L"Button 'cos' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::UNARY_OPERATOR == Type, L"Button 'cos' should have correct type.");
			}
			// divide
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("divide")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_DIVIDE_ID), Id, L"Button 'divide' should have correct ID.");
				Assert::IsTrue(wxString("/") == Label, L"Button 'divide' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::BINARY_OPERATOR == Type, L"Button 'divide' should have correct type.");
			}
			// number_8
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("number_8")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_8_ID), Id, L"Button 'number_8' should have correct ID.");
				Assert::IsTrue(wxString("8") == Label, L"Button 'number_8' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::NUMBER == Type, L"Button 'number_8' should have correct type.");
			}
			// number_5
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("number_5")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_5_ID), Id, L"Button 'number_5' should have correct ID.");
				Assert::IsTrue(wxString("5") == Label, L"Button 'number_5' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::NUMBER == Type, L"Button 'number_5' should have correct type.");
			}
			// number_2
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("number_2")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_2_ID), Id, L"Button 'number_2' should have correct ID.");
				Assert::IsTrue(wxString("2") == Label, L"Button 'number_2' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::NUMBER == Type, L"Button 'number_2' should have correct type.");
			}
			// number_0
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("number_0")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_0_ID), Id, L"Button 'number_0' should have correct ID.");
				Assert::IsTrue(wxString("0") == Label, L"Button 'number_0' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::NUMBER == Type, L"Button 'number_0' should have correct type.");
			}
		}

		TEST_METHOD(ButtonFactory_Column3Buttons_HaveCorrect_Metadata)
		{
			wxFrame* frame = new wxFrame(nullptr, wxID_ANY, "Test Frame", wxDefaultPosition, wxSize(800, 600));
			CalculatorDisplay* display = new CalculatorDisplay(frame, wxID_ANY);
			wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
			ButtonFactory::CreateColumn3Buttons(frame, display, sizer);
			// tan
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("tan")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_TAN_ID), Id, L"Button 'tan' should have correct ID.");
				Assert::IsTrue(wxString("TAN") == Label, L"Button 'tan' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::UNARY_OPERATOR == Type, L"Button 'tan' should have correct type.");
			}
			// multiply
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("multiply")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_MULTIPLY_ID), Id, L"Button 'multiply' should have correct ID.");
				Assert::IsTrue(wxString("*") == Label, L"Button 'multiply' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::BINARY_OPERATOR == Type, L"Button 'multiply' should have correct type.");
			}
			// number_9
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("number_9")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_9_ID), Id, L"Button 'number_9' should have correct ID.");
				Assert::IsTrue(wxString("9") == Label, L"Button 'number_9' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::NUMBER == Type, L"Button 'number_9' should have correct type.");
			}
			// number_6
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("number_6")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_6_ID), Id, L"Button 'number_6' should have correct ID.");
				Assert::IsTrue(wxString("6") == Label, L"Button 'number_6' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::NUMBER == Type, L"Button 'number_6' should have correct type.");
			}
			// number_3
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("number_3")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_3_ID), Id, L"Button 'number_3' should have correct ID.");
				Assert::IsTrue(wxString("3") == Label, L"Button 'number_3' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::NUMBER == Type, L"Button 'number_3' should have correct type.");
			}
			// decimal
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("decimal")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_DECIMAL_ID), Id, L"Button 'decimal' should have correct ID.");
				Assert::IsTrue(wxString(".") == Label, L"Button 'decimal' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::DECIMAL == Type, L"Button 'decimal' should have correct type.");
			}
		}

		TEST_METHOD(ButtonFactory_Column4Buttons_HaveCorrect_Metadata)
		{
			wxFrame* frame = new wxFrame(nullptr, wxID_ANY, "Test Frame", wxDefaultPosition, wxSize(800, 600));
			CalculatorDisplay* display = new CalculatorDisplay(frame, wxID_ANY);
			wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
			ButtonFactory::CreateColumn4Buttons(frame, display, sizer);
			// clear
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("clear")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_CLEAR_ID), Id, L"Button 'clear' should have correct ID.");
				Assert::IsTrue(wxString("C") == Label, L"Button 'clear' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::CLEAR == Type, L"Button 'clear' should have correct type.");
			}
			// delete
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("delete")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_BACKSPACE_ID), Id, L"Button 'delete' should have correct ID.");
				Assert::IsTrue(wxString("DEL") == Label, L"Button 'delete' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::BACKSPACE == Type, L"Button 'delete' should have correct type.");
			}
			// subtract
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("subtract")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_SUBTRACT_ID), Id, L"Button 'subtract' should have correct ID.");
				Assert::IsTrue(wxString("-") == Label, L"Button 'subtract' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::BINARY_OPERATOR == Type, L"Button 'subtract' should have correct type.");
			}
			// add
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("add")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_ADD_ID), Id, L"Button 'add' should have correct ID.");
				Assert::IsTrue(wxString("+") == Label, L"Button 'add' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::BINARY_OPERATOR == Type, L"Button 'add' should have correct type.");
			}
			// equal
			{
				const auto [Id, Label, Type] = ButtonFactory::FindButtonByName("equal")->GetButtonData();
				Assert::AreEqual(static_cast<int>(KEYPAD_EQUAL_ID), Id, L"Button 'equal' should have correct ID.");
				Assert::IsTrue(wxString("=") == Label, L"Button 'equal' should have correct label.");
				Assert::IsTrue(BUTTON_TYPE::EQUAL == Type, L"Button 'equal' should have correct type.");
			}
		}
	};
}
