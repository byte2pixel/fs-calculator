#include "DeleteButton.h"
#include "Utility.h"


wxBEGIN_EVENT_TABLE(DeleteButton, CalcButtonBase)
    EVT_LEFT_UP(DeleteButton::OnClick)
wxEND_EVENT_TABLE()

DeleteButton::DeleteButton(wxFrame* frame, const ButtonData& data, CalculatorDisplay* display)
    : CalcButtonBase(frame, data, display) {}

void DeleteButton::OnClick(wxMouseEvent& event)
{
    OnKeyboardKey();
}

void DeleteButton::OnKeyboardKey()
{
    _display->DeleteLastCharacter();
};
