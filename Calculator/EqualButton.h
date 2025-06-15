#pragma once
#include "CalcButtonBase.h"

class EqualButton final : public CalcButtonBase
{
public:
    EqualButton(wxFrame* frame, const ButtonData& data, CalculatorDisplay* display);
    ~EqualButton() override = default;
    EqualButton(const EqualButton&) = delete;
    EqualButton& operator=(const EqualButton&) = delete;
    EqualButton(EqualButton&&) = delete;
    EqualButton& operator=(EqualButton&&) = delete;

    void OnClick(wxCommandEvent& event) override;

    wxDECLARE_EVENT_TABLE();
};
