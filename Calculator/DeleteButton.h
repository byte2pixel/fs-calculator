#pragma once
#include "CalcButtonBase.h"

class DeleteButton final : public CalcButtonBase
{
private:
public:
    DeleteButton(wxFrame* frame, const ButtonData& data, CalculatorDisplay* display);
    ~DeleteButton() override = default;
    DeleteButton(const DeleteButton&) = delete;
    DeleteButton& operator=(const DeleteButton&) = delete;
    DeleteButton(DeleteButton&&) = delete;
    DeleteButton& operator=(DeleteButton&&) = delete;

    void OnClick(wxCommandEvent& event) override;

    wxDECLARE_EVENT_TABLE();
};
