#pragma once
#include "CalcButtonBase.h"

static ButtonData ClearButtonData = { KEYPAD_CLEAR_ID, "C", "C", BUTTON_TYPE::UNKNOWN };
class ClearButton final : public CalcButtonBase
{
private:
public:
    ClearButton(wxFrame* frame, CalculatorDisplay* display);
    ~ClearButton() override = default;
    ClearButton(const ClearButton&) = delete;
    ClearButton& operator=(const ClearButton&) = delete;
    ClearButton(ClearButton&&) = delete;
    ClearButton& operator=(ClearButton&&) = delete;

    void OnClick(wxCommandEvent& event) override;

    wxDECLARE_EVENT_TABLE();
};
