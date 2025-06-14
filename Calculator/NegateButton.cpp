#include "NegateButton.h"
#include "Utility.h"

wxBEGIN_EVENT_TABLE(NegateButton, CalcButtonBase)
    EVT_BUTTON(KEYPAD_NEGATIVE_ID, NegateButton::OnClick)
wxEND_EVENT_TABLE()

NegateButton::NegateButton(wxFrame* frame, CalculatorDisplay* display)
    : CalcButtonBase(frame, _button, display)
{
    this->SetToolTip("Negate the current number");
}
void NegateButton::OnClick(wxCommandEvent& event)
{
    _display->AppendToDisplay(_button);
}
