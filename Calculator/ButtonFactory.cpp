#include "ButtonFactory.h"
#include "CalcButtonBase.h"
#include "ClearButton.h"
#include "EqualButton.h"
#include "DeleteButton.h"

std::map<wxString, CalcButtonBase*> ButtonFactory::_buttons;
static const std::map<wxString, ButtonData> ButtonConfigs = {
    {"add", {.Id = KEYPAD_ADD_ID, .Label = "+", .Type = BUTTON_TYPE::BINARY_OPERATOR}},
    {"subtract", {.Id = KEYPAD_SUBTRACT_ID, .Label = "-", .Type = BUTTON_TYPE::BINARY_OPERATOR}},
    {"multiply", {.Id = KEYPAD_MULTIPLY_ID, .Label = "*", .Type = BUTTON_TYPE::BINARY_OPERATOR}},
    {"divide", {.Id = KEYPAD_DIVIDE_ID, .Label = "/", .Type = BUTTON_TYPE::BINARY_OPERATOR}},
    {"modulo", {.Id = KEYPAD_MODULO_ID, .Label = "%", .Type = BUTTON_TYPE::BINARY_OPERATOR}},
    {"equal", {.Id = KEYPAD_EQUAL_ID, .Label = "=", .Type = BUTTON_TYPE::EQUAL}},
    {"clear", {.Id = KEYPAD_CLEAR_ID, .Label = "C", .Type = BUTTON_TYPE::CLEAR}},
    {"delete", {.Id = KEYPAD_BACKSPACE_ID, .Label = "DEL", .Type = BUTTON_TYPE::BACKSPACE}},
    {"negate", {.Id = KEYPAD_NEGATE_ID, .Label = "+/-", .Type = BUTTON_TYPE::NEGATE}},
    {"cos", {.Id = KEYPAD_COS_ID, .Label = "COS", .Type = BUTTON_TYPE::UNARY_OPERATOR}},
    {"sin", {.Id = KEYPAD_SIN_ID, .Label = "SIN", .Type = BUTTON_TYPE::UNARY_OPERATOR}},
    {"tan", {.Id = KEYPAD_TAN_ID, .Label = "TAN", .Type = BUTTON_TYPE::UNARY_OPERATOR}},
    {"decimal", {.Id = KEYPAD_DECIMAL_ID, .Label = ".", .Type = BUTTON_TYPE::DECIMAL}},
    {"number_0", {.Id = KEYPAD_0_ID, .Label = "0", .Type = BUTTON_TYPE::NUMBER}},
    {"number_1", {.Id = KEYPAD_1_ID, .Label = "1", .Type = BUTTON_TYPE::NUMBER}},
    {"number_2", {.Id = KEYPAD_2_ID, .Label = "2", .Type = BUTTON_TYPE::NUMBER}},
    {"number_3", {.Id = KEYPAD_3_ID, .Label = "3", .Type = BUTTON_TYPE::NUMBER}},
    {"number_4", {.Id = KEYPAD_4_ID, .Label = "4", .Type = BUTTON_TYPE::NUMBER}},
    {"number_5", {.Id = KEYPAD_5_ID, .Label = "5", .Type = BUTTON_TYPE::NUMBER}},
    {"number_6", {.Id = KEYPAD_6_ID, .Label = "6", .Type = BUTTON_TYPE::NUMBER}},
    {"number_7", {.Id = KEYPAD_7_ID, .Label = "7", .Type = BUTTON_TYPE::NUMBER}},
    {"number_8", {.Id = KEYPAD_8_ID, .Label = "8", .Type = BUTTON_TYPE::NUMBER}},
    {"number_9", {.Id = KEYPAD_9_ID, .Label = "9", .Type = BUTTON_TYPE::NUMBER}}
};

static const std::vector<ButtonLayoutData> Column1Layout = {
    {.Name = "sin" },
    {.Name = "modulo" },
    {.Name = "number_7" },
    {.Name = "number_4" },
    {.Name = "number_1" },
    {.Name = "negate" }
};

static const std::vector<ButtonLayoutData> Column2Layout = {
    {.Name = "cos" },
    {.Name = "divide" },
    {.Name = "number_8" },
    {.Name = "number_5" },
    {.Name = "number_2" },
    {.Name = "number_0" }
};

static const std::vector<ButtonLayoutData> Column3Layout = {
    {.Name = "tan" },
    {.Name = "multiply" },
    {.Name = "number_9" },
    {.Name = "number_6" },
    {.Name = "number_3" },
    {.Name = "decimal" }
};

static const std::vector<ButtonLayoutData> Column4Layout = {
    {.Name = "clear" },
    {.Name = "delete" },
    {.Name = "subtract" },
    {.Name = "add" },
    {.Name = "equal", .Proportion = 2 }
};

void ButtonFactory::ApplyLayout(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer,
    const std::vector<ButtonLayoutData>& layoutData)
{
    for (const ButtonLayoutData& data : layoutData) {
        if (CalcButtonBase* button = CreateButtonByName(frame, data.Name, display)) {
            _buttons[data.Name] = button;
            sizer->Add(button, data.Proportion, wxEXPAND | wxALL, data.Border);
        }
    }
}

void ButtonFactory::CreateColumn1Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer)
{
    ApplyLayout(frame, display, sizer, Column1Layout);
}

void ButtonFactory::CreateColumn2Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer)
{
    ApplyLayout(frame, display, sizer, Column2Layout);
}

void ButtonFactory::CreateColumn3Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer)
{
    ApplyLayout(frame, display, sizer, Column3Layout);
}

void ButtonFactory::CreateColumn4Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer)
{
    ApplyLayout(frame, display, sizer, Column4Layout);
}

CalcButtonBase* ButtonFactory::CreateButtonByName(wxFrame* frame, const wxString& name, CalculatorDisplay* display)
{
    if (!ButtonConfigs.contains(name))
        return nullptr;

    const ButtonData& buttonData = ButtonConfigs.at(name);
    return CreateButton(frame, buttonData, display);
}

CalcButtonBase* ButtonFactory::CreateButton(wxFrame* frame, const ButtonData& buttonData, CalculatorDisplay* display)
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
        return new ClearButton(frame, buttonData, display);
    case BUTTON_TYPE::BACKSPACE:
        return new DeleteButton(frame, buttonData, display);
    case BUTTON_TYPE::EQUAL:
        return new EqualButton(frame, buttonData, display);
    }
    return nullptr;
}

CalcButtonBase* ButtonFactory::FindButtonByName(const wxString& name)
{
    return _buttons.contains(name) ? _buttons.at(name) : nullptr;
}

void ButtonFactory::Reset()
{
	_buttons.clear();
}
