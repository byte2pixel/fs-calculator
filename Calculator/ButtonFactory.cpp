#include "ButtonFactory.h"
#include "CalcButtonBase.h"
#include "ClearButton.h"
#include "EqualButton.h"
#include "DeleteButton.h"

void ButtonFactory::CreateColumn1Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer)
{
    sizer->Add(CreateSinButton(frame, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateNumberButton(frame, KEYPAD_MODULO_ID, "%", "%", BUTTON_TYPE::BINARY_OPERATOR, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateNumberButton(frame, KEYPAD_7_ID, "7", "7", BUTTON_TYPE::NUMBER, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateNumberButton(frame, KEYPAD_4_ID, "4", "4", BUTTON_TYPE::NUMBER, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateNumberButton(frame, KEYPAD_1_ID, "1", "1", BUTTON_TYPE::NUMBER, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateNegateButton(frame, display), 1, wxEXPAND | wxALL, 2);
}

void ButtonFactory::CreateColumn2Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer)
{
    sizer->Add(CreateCosButton(frame, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateDivideButton(frame, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateNumberButton(frame, KEYPAD_8_ID, "8", "8", BUTTON_TYPE::NUMBER, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateNumberButton(frame, KEYPAD_5_ID, "5", "5", BUTTON_TYPE::NUMBER, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateNumberButton(frame, KEYPAD_2_ID, "2", "2", BUTTON_TYPE::NUMBER, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateNumberButton(frame, KEYPAD_0_ID, "0", "0", BUTTON_TYPE::NUMBER, display), 1, wxEXPAND | wxALL, 2);
}

void ButtonFactory::CreateColumn3Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer)
{
    sizer->Add(CreateTanButton(frame, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateMultiplyButton(frame, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateNumberButton(frame, KEYPAD_9_ID, "9", "9", BUTTON_TYPE::NUMBER, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateNumberButton(frame, KEYPAD_6_ID, "6", "6", BUTTON_TYPE::NUMBER, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateNumberButton(frame, KEYPAD_3_ID, "3", "3", BUTTON_TYPE::NUMBER, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateDecimalButton(frame, display), 1, wxEXPAND | wxALL, 2);
}

void ButtonFactory::CreateColumn4Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer,
                                         CalculatorProcessor* equationProvider)
{
    sizer->Add(CreateClearButton(frame, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateDeleteButton(frame, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateSubtractButton(frame, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateAddButton(frame, display), 1, wxEXPAND | wxALL, 2);
    sizer->Add(CreateEqualButton(frame, display, equationProvider), 2, wxEXPAND | wxALL, 2);
}

wxButton* ButtonFactory::CreateButton(wxFrame* frame, const ButtonData& buttonData, CalculatorDisplay* display)
{
    switch (buttonData.Type)
    {
    case BUTTON_TYPE::BINARY_OPERATOR:
    case BUTTON_TYPE::UNARY_OPERATOR:
    case BUTTON_TYPE::DECIMAL:
    case BUTTON_TYPE::NUMBER:
    case BUTTON_TYPE::NEGATE:
    case BUTTON_TYPE::UNKNOWN:
        return new CalcButtonBase(frame, buttonData, display);
    case BUTTON_TYPE::CLEAR:
    case BUTTON_TYPE::BACKSPACE:
    case BUTTON_TYPE::EQUAL:
        return nullptr;
    }
    return nullptr;
}

wxButton* ButtonFactory::CreateAddButton(wxFrame* frame, CalculatorDisplay* display)
{
    const ButtonData addButtonData = {.Id = KEYPAD_ADD_ID, .Value = "+", .Label = "+", .Type = BUTTON_TYPE::BINARY_OPERATOR};
    return CreateButton(frame, addButtonData, display);
}

wxButton* ButtonFactory::CreateSubtractButton(wxFrame* frame, CalculatorDisplay* display)
{
    const ButtonData subtractButtonData = {.Id = KEYPAD_SUBTRACT_ID, .Value = "-", .Label = "-", .Type = BUTTON_TYPE::BINARY_OPERATOR};
    return CreateButton(frame, subtractButtonData, display);
}

wxButton* ButtonFactory::CreateMultiplyButton(wxFrame* frame, CalculatorDisplay* display)
{
    const ButtonData multiplyButtonData = {.Id = KEYPAD_MULTIPLY_ID, .Value = "*", .Label = "*", .Type = BUTTON_TYPE::BINARY_OPERATOR};
    return CreateButton(frame, multiplyButtonData, display);
}

wxButton* ButtonFactory::CreateDivideButton(wxFrame* frame, CalculatorDisplay* display)
{
    const ButtonData divideButtonData = {.Id = KEYPAD_DIVIDE_ID, .Value = "/", .Label = "/", .Type = BUTTON_TYPE::BINARY_OPERATOR};
    return CreateButton(frame, divideButtonData, display);
}

wxButton* ButtonFactory::CreateEqualButton(wxFrame* frame, CalculatorDisplay* display, CalculatorProcessor* equationProvider)
{
    const ButtonData equalButtonData = {.Id = KEYPAD_EQUAL_ID, .Value = "=", .Label = "=", .Type = BUTTON_TYPE::EQUAL};
    return new EqualButton(frame, equalButtonData, display, equationProvider);
}

wxButton* ButtonFactory::CreateClearButton(wxFrame* frame, CalculatorDisplay* display)
{
    const ButtonData clearButtonData = {.Id = KEYPAD_CLEAR_ID, .Value = "C", .Label = "C", .Type = BUTTON_TYPE::CLEAR};
    return new ClearButton(frame, clearButtonData, display);
}

wxButton* ButtonFactory::CreateDeleteButton(wxFrame* frame, CalculatorDisplay* display)
{
    const ButtonData deleteButtonData = {.Id = KEYPAD_BACKSPACE_ID, .Value = "DEL", .Label = "DEL", .Type = BUTTON_TYPE::BACKSPACE};
    return new DeleteButton(frame, deleteButtonData, display);
}

wxButton* ButtonFactory::CreateNegateButton(wxFrame* frame, CalculatorDisplay* display)
{
    const ButtonData negateButtonData = {.Id = KEYPAD_NEGATE_ID, .Value = "+/-", .Label = "+/-", .Type = BUTTON_TYPE::NEGATE};
    return CreateButton(frame, negateButtonData, display);
}

wxButton* ButtonFactory::CreateCosButton(wxFrame* frame, CalculatorDisplay* display)
{
    const ButtonData cosButtonData = {.Id = KEYPAD_COS_ID, .Value = "COS", .Label = "COS", .Type = BUTTON_TYPE::UNARY_OPERATOR};
    return CreateButton(frame, cosButtonData, display);
}

wxButton* ButtonFactory::CreateSinButton(wxFrame* frame, CalculatorDisplay* display)
{
    const ButtonData sinButtonData = {.Id = KEYPAD_SIN_ID, .Value = "SIN", .Label = "SIN", .Type = BUTTON_TYPE::UNARY_OPERATOR};
    return CreateButton(frame, sinButtonData, display);
}

wxButton* ButtonFactory::CreateTanButton(wxFrame* frame, CalculatorDisplay* display)
{
    const ButtonData tanButtonData = {.Id = KEYPAD_TAN_ID, .Value = "TAN", .Label = "TAN", .Type = BUTTON_TYPE::UNARY_OPERATOR};
    return CreateButton(frame, tanButtonData, display);
}

wxButton* ButtonFactory::CreateDecimalButton(wxFrame* frame, CalculatorDisplay* display)
{
    const ButtonData decimalButtonData = {.Id = KEYPAD_DECIMAL_ID, .Value = ".", .Label = ".", .Type = BUTTON_TYPE::DECIMAL};
    return CreateButton(frame, decimalButtonData, display);
}

wxButton* ButtonFactory::CreateNumberButton(wxFrame* frame, int id, const wxString& value, const wxString& label, BUTTON_TYPE type,
                                            CalculatorDisplay* display)
{
    const ButtonData buttonData = {id, value, label, type};
    return CreateButton(frame, buttonData, display);
}
