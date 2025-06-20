#include "ClearButton.h"
#include "Utility.h"


wxBEGIN_EVENT_TABLE(ClearButton, CalcButtonBase)
    EVT_LEFT_UP(ClearButton::OnClick)
wxEND_EVENT_TABLE()

ClearButton::ClearButton(wxFrame* frame, const ButtonData& data, CalculatorDisplay* display)
    : CalcButtonBase(frame, data, display) {}

void ClearButton::OnClick(wxMouseEvent& event)
{
    OnKeyboardKey();
}

void ClearButton::OnKeyboardKey()
{
    _display->ClearDisplay();
};
