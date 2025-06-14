#include "CalculatorDisplay.h"

CalculatorDisplay::CalculatorDisplay(wxFrame* frame, const int id, const wxString& initialText) :
    wxTextCtrl(frame, id, initialText, wxDefaultPosition, wxDefaultSize, wxTE_RIGHT | wxTE_NO_VSCROLL | wxTE_READONLY),
    _displayText(initialText)
{
    this->wxTextCtrl::SetFont(wxFont(24, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
    this->wxTextCtrl::SetMaxLength(24);
}

void CalculatorDisplay::DeleteLastCharacter()
{
    _displayText.RemoveLast();
    if (!_equationText.IsEmpty())
    {
        _equationText.RemoveLast();
        if (_equationText.Last() == ' ')
        {
            _equationText.RemoveLast(); // Remove the space before the operator
        }
    }
    this->SetLabel(_displayText);
}

void CalculatorDisplay::ClearDisplay()
{
    _displayText.clear();
    _equationText.clear();
    this->SetLabel(_displayText);
}

void CalculatorDisplay::AppendToDisplay(const wxString& text)
{
    // TODO handle clearing if last button was equal
    _displayText.append(text);
    this->SetLabel(_displayText);

    const bool isNumberOrDecimal = text[0] >= '0' && text[0] <= '9' || text[0] == '.';

    if (!_equationText.IsEmpty() && !isNumberOrDecimal &&
        (_equationText.Last() != ' '))
    {
        _equationText.append(" ");
    }

    _equationText.append(text);

    // If we just added an operator, add a space after it too
    if (!isNumberOrDecimal && text.Last() != ' ')
    {
        _equationText.append(" ");
    }
}

const wxString& CalculatorDisplay::GetEquationText() const
{
    return _equationText;
}
