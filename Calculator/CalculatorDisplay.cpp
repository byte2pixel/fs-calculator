#include "CalculatorDisplay.h"

CalculatorDisplay::CalculatorDisplay(wxFrame* frame, const int id, const wxString& initialText) :
    wxTextCtrl(frame, id, initialText, wxDefaultPosition, wxDefaultSize, wxTE_RIGHT | wxTE_NO_VSCROLL | wxTE_READONLY), _equationText(initialText)
{
    this->wxTextCtrl::SetFont(wxFont(24, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
    this->wxTextCtrl::SetMaxLength(24);
}

void CalculatorDisplay::DeleteLastCharacter()
{
    _equationText.RemoveLast();
    this->SetLabel(_equationText);
}

void CalculatorDisplay::ClearDisplay()
{
    _equationText.clear();
    this->SetLabel(_equationText);
}

void CalculatorDisplay::AppendToDisplay(const wxString& text)
{
    // TODO handle clearing if last button was equal
    _equationText.append(text);
    this->SetLabel(_equationText);
}
