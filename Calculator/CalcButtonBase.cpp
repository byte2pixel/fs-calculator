#include "CalcButtonBase.h"

CalcButtonBase::CalcButtonBase(wxFrame* frame, const ButtonLayout& layout,
    CalculatorDisplay* display) : wxButton(frame, layout.Id, layout.Label, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE), _display(display), _type(layout.Type), _buttonId(layout.Id)
{
    // TODO: add custom mouse hover logic to provide better look and feel.
    const wxFont buttonFont(24, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_SLANT, wxFONTWEIGHT_BOLD);
    this->wxButton::SetMinSize(wxSize(100,100));
    this->wxButton::SetFont(buttonFont);
    switch (_type)
    {
        case CALCULATOR_BUTTON_TYPE::NUMBER:
        case CALCULATOR_BUTTON_TYPE::DECIMAL:
        case CALCULATOR_BUTTON_TYPE::NEGATIVE:
            this->wxButton::SetBackgroundColour(wxColor(50, 50, 50));
            this->wxButton::SetForegroundColour(wxColor(255, 255, 255));
            break;
        case CALCULATOR_BUTTON_TYPE::BINARY_OPERATOR:
            this->wxButton::SetBackgroundColour(wxColor(100, 100, 200));
            this->wxButton::SetForegroundColour(wxColor(255, 255, 255));
            break;
        case CALCULATOR_BUTTON_TYPE::UNARY_OPERATOR:
            this->wxButton::SetBackgroundColour(wxColor(200, 150, 0));
            break;
        case CALCULATOR_BUTTON_TYPE::CLEAR:
        case CALCULATOR_BUTTON_TYPE::BACKSPACE:
            this->wxButton::SetBackgroundColour(wxColor(190, 40, 40));
            break;
        case CALCULATOR_BUTTON_TYPE::EQUAL:
            this->wxButton::SetBackgroundColour(wxColor(50, 180, 50));
            this->wxButton::SetForegroundColour(wxColor(255, 255, 255));
            break;
        case CALCULATOR_BUTTON_TYPE::OTHER:
            this->wxButton::SetBackgroundColour(*wxWHITE);
            break;
    }
    this->wxButton::Layout();
}
