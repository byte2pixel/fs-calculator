#pragma once
#include "B2PMath.h"
#include "CalcButtonBase.h"

static ButtonData EqualButtonData = { KEYPAD_EQUAL_ID, "=", "=", BUTTON_TYPE::EQUAL };
class EqualButton final : public CalcButtonBase
{
private:
    B2PMath* _solver;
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
