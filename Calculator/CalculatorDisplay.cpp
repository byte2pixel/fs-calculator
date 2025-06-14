#include "CalculatorDisplay.h"
#include "Utility.h"

CalculatorDisplay::CalculatorDisplay(wxFrame* frame, const int id, EquationProvider* equationProvider) :
    wxTextCtrl(frame, id, "0", wxDefaultPosition, wxDefaultSize, wxTE_RIGHT | wxTE_NO_VSCROLL | wxTE_READONLY),
    _displayText("0"), _equationProvider(equationProvider)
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
    _displayText.RemoveLast();
    if (_displayText.IsEmpty())
    {
        ClearDisplay();
        return;
    }
    this->SetLabel(_displayText);
}

void CalculatorDisplay::ClearDisplay()
{
    _displayText.clear();
    _equationProvider->ClearEquation();
    _displayText = "0";
    _needsCleared = true;
    this->SetLabel(_displayText);
}

void CalculatorDisplay::AppendToDisplay(const ButtonData& button)
{
    if (_needsCleared)
    {
        if (button.Type == BUTTON_TYPE::NUMBER || button.Type == BUTTON_TYPE::DECIMAL)
        {
            ClearDisplay();
            _displayText = "";
        } else
        {

        }
    }
    _needsCleared = false;
    _equationProvider->AddToEquation(button);
    // get equation remove all spaces from it then set label
    wxString equation = _equationProvider->GetEquation();
    equation.Replace(" ", "");
    _displayText = equation;
    this->SetLabel(_displayText);
}

void CalculatorDisplay::SetSolved(const wxString& result)
{
    SetLabel(result);
    _displayText = result;
    _equationProvider->SetEquation(result);
    _needsCleared = true;
}
