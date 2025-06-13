#pragma once
#include <cstdint>
#include <wx/wx.h>

#include "CalculatorDisplay.h"

enum class CALCULATOR_BUTTON_TYPE : uint8_t
{
    NUMBER,
    UNARY_OPERATOR,
    BINARY_OPERATOR,
    DECIMAL,
    NEGATIVE,
    CLEAR,
    BACKSPACE,
    EQUAL,
    OTHER
};

struct ButtonLayout {
    wxString Label;
    int Id;
    CALCULATOR_BUTTON_TYPE Type;
};

class CalcButtonBase : public wxButton
{
private:
    CalculatorDisplay *_display = nullptr;
    CALCULATOR_BUTTON_TYPE _type = CALCULATOR_BUTTON_TYPE::OTHER;
    int _buttonId = 0;
public:
    CalcButtonBase(wxFrame *frame, const ButtonLayout& layout, CalculatorDisplay *display);
    ~CalcButtonBase() override = default;

    CalcButtonBase(const CalcButtonBase&) = delete;
    CalcButtonBase& operator=(const CalcButtonBase&) = delete;
    CalcButtonBase(CalcButtonBase&&) = delete;
    CalcButtonBase& operator=(CalcButtonBase&&) = delete;
};
