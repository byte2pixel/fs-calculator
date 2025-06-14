#pragma once
#include "CalcButtonBase.h"

class NegateButton final : public CalcButtonBase
{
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
