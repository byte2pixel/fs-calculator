#pragma once
#include "CalcButtonBase.h"


static ButtonData CosButtonData = { KEYPAD_COS_ID, "COS", "COS", BUTTON_TYPE::UNARY_OPERATOR };
class CosButton final : public CalcButtonBase
{
public:
    CosButton(wxFrame* frame, CalculatorDisplay* display);
    ~CosButton() override = default;

    CosButton(const CosButton&) = delete;
    CosButton& operator=(const CosButton&) = delete;
    CosButton(CosButton&&) = delete;
    CosButton& operator=(CosButton&&) = delete;

    void OnClick(wxCommandEvent& event) override;

    wxDECLARE_EVENT_TABLE();

};
