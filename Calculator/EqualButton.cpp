#include "EqualButton.h"
#include "Utility.h"

wxBEGIN_EVENT_TABLE(EqualButton, CalcButtonBase)
    EVT_LEFT_UP(EqualButton::OnClick)
wxEND_EVENT_TABLE()

EqualButton::EqualButton(wxFrame* frame, const ButtonData& data, CalculatorDisplay* display)
    : CalcButtonBase(frame, data, display) {}

void EqualButton::OnClick(wxMouseEvent& event)
{
    OnKeyboardKey();
}

void EqualButton::OnKeyboardKey()
{
    if (_display)
    {
        if (const wxString result = CalculatorProcessor::GetInstance()->EvaluateExpression() ; !result.IsEmpty())
        {
            _display->SetSolved(result);
        }
    }
}
