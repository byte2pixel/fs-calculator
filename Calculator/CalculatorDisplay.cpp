#include "CalculatorDisplay.h"

CalculatorDisplay::CalculatorDisplay(wxFrame* frame, const int id, const wxString& initialText) :
    wxTextCtrl(frame, id, initialText, wxDefaultPosition, wxDefaultSize, wxTE_RIGHT | wxTE_NO_VSCROLL | wxTE_READONLY), _displayText(initialText)
{
    this->wxTextCtrl::SetFont(wxFont(24, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
    this->wxTextCtrl::SetMaxLength(24);
}

void CalculatorDisplay::DeleteLastCharacter()
{
    _displayText.RemoveLast();
    this->SetLabel(_displayText);
}

void CalculatorDisplay::ClearDisplay()
{
    _displayText.clear();
    this->SetLabel(_displayText);
}

void CalculatorDisplay::AppendToDisplay(const wxString& text)
{
    // TODO handle clearing if last button was equal
    _displayText.append(text);
    this->SetLabel(_displayText);
}
