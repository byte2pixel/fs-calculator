#pragma once
#include "B2PMath.h"
#include "CalcButtonBase.h"

class EqualButton final : public CalcButtonBase
{
private:
    B2PMath _solver = B2PMath();
public:
    EqualButton(wxFrame* frame, CalculatorDisplay* display);
    ~EqualButton() override = default;
    EqualButton(const EqualButton&) = delete;
    EqualButton& operator=(const EqualButton&) = delete;
    EqualButton(EqualButton&&) = delete;
    EqualButton& operator=(EqualButton&&) = delete;

    void OnClick(wxCommandEvent& event) override;

    wxDECLARE_EVENT_TABLE();
};
