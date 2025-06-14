#pragma once
#include "CalcButtonBase.h"

static ButtonData EqualButtonData = { KEYPAD_EQUAL_ID, "=", "=", BUTTON_TYPE::EQUAL };
class EqualButton final : public CalcButtonBase
{
private:
    EquationProvider* _equationProvider = nullptr;
public:
    EqualButton(wxFrame* frame, CalculatorDisplay* display, EquationProvider* equationProvider);
    ~EqualButton() override = default;
    EqualButton(const EqualButton&) = delete;
    EqualButton& operator=(const EqualButton&) = delete;
    EqualButton(EqualButton&&) = delete;
    EqualButton& operator=(EqualButton&&) = delete;

    void OnClick(wxCommandEvent& event) override;

    wxDECLARE_EVENT_TABLE();
};
