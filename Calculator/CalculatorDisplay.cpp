#include "CalculatorDisplay.h"

CalculatorDisplay::CalculatorDisplay(wxFrame* frame, const int id, const wxString& initialText) :
    wxTextCtrl(frame, id, initialText, wxDefaultPosition, wxDefaultSize, wxTE_RIGHT | wxTE_NO_VSCROLL | wxTE_READONLY)
{
    this->wxTextCtrl::SetFont(wxFont(24, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
    this->wxTextCtrl::SetMaxLength(24);
}
