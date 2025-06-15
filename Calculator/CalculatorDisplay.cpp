#include "wx/wx.h"
#include <wx/gdicmn.h>
#include <wx/textctrl.h>

#include "CalculatorDisplay.h"
#include "Utility.h"

wxString CalculatorDisplay::Sanitize(const wxString& input)
{
    wxString sanitized = input;
    sanitized.Replace(" ", "");
    return sanitized;
}

CalculatorDisplay::CalculatorDisplay(wxFrame* frame, const int id) :
    wxTextCtrl(frame, id, "0", wxDefaultPosition, wxDefaultSize, wxTE_RIGHT | wxTE_READONLY | wxNO_BORDER)
{
    _needsCleared = true;
    CalculatorProcessor::GetInstance()->ClearEquation();
    this->wxTextCtrl::SetFont(wxFont(24, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
    this->wxTextCtrl::SetBackgroundColour(wxColour(18, 18, 18));
    this->wxTextCtrl::SetForegroundColour(wxColour(43, 210, 171));
    this->wxTextCtrl::SetMaxLength(24);
}

void CalculatorDisplay::DeleteLastCharacter()
{
    const wxString label = CalculatorProcessor::GetInstance()->DeleteLastCharacter();
    this->SetValue(Sanitize(label));
}

void CalculatorDisplay::ClearDisplay()
{
    CalculatorProcessor::GetInstance()->ClearEquation();
    _needsCleared = true;
    this->SetValue("0");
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
    const wxString label = Sanitize(CalculatorProcessor::GetInstance()->AddToEquation(button));
    this->SetValue(label);
}

void CalculatorDisplay::SetSolved(const wxString& result)
{
    this->SetValue(result);
    CalculatorProcessor::GetInstance()->SetEquation(result);
    _needsCleared = true;
}
