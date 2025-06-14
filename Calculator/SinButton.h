#pragma once
#include "CalcButtonBase.h"

static ButtonData SinButtonData = { KEYPAD_SIN_ID, "SIN", "SIN", BUTTON_TYPE::UNARY_OPERATOR };
class SinButton final : public CalcButtonBase
{
public:
    SinButton(wxFrame* frame, CalculatorDisplay* display);
    ~SinButton() override = default;

    SinButton(const SinButton&) = delete;
    SinButton& operator=(const SinButton&) = delete;
    SinButton(SinButton&&) = delete;
    SinButton& operator=(SinButton&&) = delete;
};
