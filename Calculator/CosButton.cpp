#include "CosButton.h"

wxBEGIN_EVENT_TABLE(CosButton, CalcButtonBase)
    EVT_BUTTON(KEYPAD_COS_ID, CosButton::OnClick)
wxEND_EVENT_TABLE()

CosButton::CosButton(wxFrame* frame, CalculatorDisplay* display)
    : CalcButtonBase(frame, CosButtonData, display)
{
}

void CosButton::OnClick(wxCommandEvent& event)
{
    _display->AppendToDisplay(CosButtonData);
}
