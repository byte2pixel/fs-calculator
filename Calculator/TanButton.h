#pragma once
#include "CalcButtonBase.h"

static ButtonData TanButtonData = { KEYPAD_TAN_ID, "TAN", "TAN", BUTTON_TYPE::UNARY_OPERATOR };
class TanButton final : public CalcButtonBase
{
public:
    TanButton(wxFrame* frame, CalculatorDisplay* display);
    ~TanButton() override = default;

    TanButton(const TanButton&) = delete;
    TanButton& operator=(const TanButton&) = delete;
    TanButton(TanButton&&) = delete;
    TanButton& operator=(TanButton&&) = delete;
};
