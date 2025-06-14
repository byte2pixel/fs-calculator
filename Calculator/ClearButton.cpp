#include "ClearButton.h"
#include "Utility.h"


wxBEGIN_EVENT_TABLE(ClearButton, CalcButtonBase)
    EVT_BUTTON(KEYPAD_CLEAR_ID, ClearButton::OnClick)
wxEND_EVENT_TABLE()

ClearButton::ClearButton(wxFrame* frame, CalculatorDisplay* display)
    : CalcButtonBase(frame, ClearButtonData, display)
{
    this->SetToolTip("Clear");
}

void ClearButton::OnClick(wxCommandEvent& event)
{
    _display->ClearDisplay();
    event.Skip();
};
