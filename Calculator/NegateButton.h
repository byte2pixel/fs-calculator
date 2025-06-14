#pragma once
#include "CalcButtonBase.h"

class NegateButton final : public CalcButtonBase
{
private:
    ButtonData _button = { KEYPAD_NEGATE_ID, "+/-", "-", BUTTON_TYPE::NEGATE };
public:
    NegateButton(wxFrame* frame, CalculatorDisplay* display);
    ~NegateButton() override = default;
    NegateButton(const NegateButton&) = delete;
    NegateButton& operator=(const NegateButton&) = delete;
    NegateButton(NegateButton&&) = delete;
    NegateButton& operator=(NegateButton&&) = delete;

    void OnClick(wxCommandEvent& event) override;

    wxDECLARE_EVENT_TABLE();
};
