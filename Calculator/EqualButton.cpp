#include "EqualButton.h"
#include "Utility.h"

wxBEGIN_EVENT_TABLE(EqualButton, CalcButtonBase)
    EVT_BUTTON(KEYPAD_EQUAL_ID, EqualButton::OnClick)
wxEND_EVENT_TABLE()

EqualButton::EqualButton(wxFrame* frame, const ButtonData& data, CalculatorDisplay* display)
    : CalcButtonBase(frame, data, display)
{
    this->SetToolTip("Calculate");
}

void EqualButton::OnClick(wxCommandEvent& event)
{
    if (_display)
    {
        if (const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression() ; !result.IsEmpty())
        {
            _display->SetSolved(result);
        }
    }
}
