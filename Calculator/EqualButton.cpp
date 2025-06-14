#include "EqualButton.h"

#include "B2PMath.h"
#include "Utility.h"

wxBEGIN_EVENT_TABLE(EqualButton, CalcButtonBase)
    EVT_BUTTON(KEYPAD_EQUAL_ID, EqualButton::OnClick)
wxEND_EVENT_TABLE()

EqualButton::EqualButton(wxFrame* frame, CalculatorDisplay* display, EquationProvider* equationProvider)
    : CalcButtonBase(frame, EqualButtonData, display)
{
    _solver = new B2PMath(equationProvider);
    this->SetToolTip("Calculate");
}

void EqualButton::OnClick(wxCommandEvent& event)
{
    if (_display)
    {
        if (const wxString result = _solver->EvaluateExpression() ; !result.IsEmpty())
        {
            _display->SetSolved(result);
        }
    }
}
