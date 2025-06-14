#include "CalculatorDisplay.h"
#include "Utility.h"

wxString CalculatorDisplay::Sanitize(const wxString& input)
{
    wxString sanitized = input;
    sanitized.Replace(" ", "");
    return sanitized;
}

CalculatorDisplay::CalculatorDisplay(wxFrame* frame, const int id, EquationProvider* equationProvider) :
    wxTextCtrl(frame, id, "0", wxDefaultPosition, wxDefaultSize, wxTE_RIGHT | wxTE_NO_VSCROLL | wxTE_READONLY),
    _equationProvider(equationProvider)
{
    _needsCleared = true;
    _equationProvider->ClearEquation();
    this->wxTextCtrl::SetFont(wxFont(24, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
    this->wxTextCtrl::SetMaxLength(24);
}

void CalculatorDisplay::DeleteLastCharacter()
{
    // TODO verify this is working again and
    // move this to the EquationProvider
    const wxString label = _equationProvider->DeleteLastCharacter();
    SetLabel(Sanitize(label));
}

void CalculatorDisplay::ClearDisplay()
{
    _equationProvider->ClearEquation();
    _needsCleared = true;
    this->SetLabel("0");
}

void CalculatorDisplay::AppendToDisplay(const ButtonData& button)
{
    if (_needsCleared)
    {
        if (button.Type == BUTTON_TYPE::NUMBER || button.Type == BUTTON_TYPE::DECIMAL)
        {
            ClearDisplay();
        }
    }
    _needsCleared = false;
    const wxString label = Sanitize(_equationProvider->AddToEquation(button));
    SetLabel(label);
}

void CalculatorDisplay::SetSolved(const wxString& result)
{
    SetLabel(result);
    _equationProvider->SetEquation(result);
    _needsCleared = true;
}
