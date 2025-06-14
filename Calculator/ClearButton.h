#pragma once
#include "CalcButtonBase.h"

class ClearButton final : public CalcButtonBase
{
private:
public:
    ClearButton(wxFrame* frame, const ButtonData& data, CalculatorDisplay* display);
    ~ClearButton() override = default;
    ClearButton(const ClearButton&) = delete;
    ClearButton& operator=(const ClearButton&) = delete;
    ClearButton(ClearButton&&) = delete;
    ClearButton& operator=(ClearButton&&) = delete;

    void OnClick(wxCommandEvent& event) override;

    wxDECLARE_EVENT_TABLE();
};
