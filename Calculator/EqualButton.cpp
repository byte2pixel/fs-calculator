#include "EqualButton.h"

#include "B2PMath.h"
#include "Utility.h"

wxBEGIN_EVENT_TABLE(EqualButton, CalcButtonBase)
    EVT_BUTTON(KEYPAD_EQUAL_ID, EqualButton::OnClick)
wxEND_EVENT_TABLE()

EqualButton::EqualButton(wxFrame* frame, CalculatorDisplay* display)
    : CalcButtonBase(frame, { "=", KEYPAD_EQUAL_ID, CALCULATOR_BUTTON_TYPE::EQUAL }, display)
{
    this->SetToolTip("Calculate");
}

void EqualButton::OnClick(wxCommandEvent& event)
{
    if (_display)
    {
        if (const wxString result = _display->GetLabel(); !result.IsEmpty())
        {
            B2PMath math;
            const wxString evaluated = math.EvaluateExpression(result);
            _display->SetLabel(evaluated);
        }
    }
}
