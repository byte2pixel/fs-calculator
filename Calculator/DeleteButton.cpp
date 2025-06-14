#include "DeleteButton.h"
#include "Utility.h"


wxBEGIN_EVENT_TABLE(DeleteButton, CalcButtonBase)
    EVT_BUTTON(KEYPAD_BACKSPACE_ID, DeleteButton::OnClick)
wxEND_EVENT_TABLE()

DeleteButton::DeleteButton(wxFrame* frame, const ButtonData& data, CalculatorDisplay* display)
    : CalcButtonBase(frame, data, display)
{
    this->SetToolTip("Delete");
}

void DeleteButton::OnClick(wxCommandEvent& event)
{
    _display->DeleteLastCharacter();
};
