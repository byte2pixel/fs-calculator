#include "CalcButtonBase.h"

#include "wx/graphics.h"
#include "wx/dcbuffer.h"

wxBEGIN_EVENT_TABLE(CalcButtonBase, wxButton)
    EVT_PAINT(CalcButtonBase::OnCustomPaint)
    EVT_SIZE(CalcButtonBase::OnResize)
    EVT_ENTER_WINDOW(CalcButtonBase::OnMouseEnter)
    EVT_LEAVE_WINDOW(CalcButtonBase::OnMouseLeave)
    EVT_BUTTON(wxID_ANY, CalcButtonBase::OnClick) // Catch all button click events
wxEND_EVENT_TABLE()

#pragma region Font Size Breakpoints

struct FontSizeBreakpoint {
    int MinSize;    // Minimum of width or height
    int FontSize;
};

static const FontSizeBreakpoint FontBreakpoints[] = {
    {0,   18},
    {80,  24},
    {100, 32},
    {120, 40},
    {140, 48}
};

static constexpr int NumBreakpoints = sizeof(FontBreakpoints) / sizeof(FontSizeBreakpoint);

#pragma endregion

CalcButtonBase::CalcButtonBase(wxFrame* frame, const ButtonLayout& layout,
                               CalculatorDisplay* display) : wxButton(frame, layout.Id, "", wxDefaultPosition, wxDefaultSize, wxBORDER_NONE),
                                                             _type(layout.Type), _buttonId(layout.Id), _label(layout.Label), _display(display)
{
    this->wxButton::SetBackgroundStyle(wxBG_STYLE_PAINT);
    const wxFont buttonFont(24, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_SLANT, wxFONTWEIGHT_BOLD);
    this->wxButton::SetMinSize(wxSize(100,100));
    this->wxButton::SetFont(buttonFont);
    switch (_type)
    {
        case CALCULATOR_BUTTON_TYPE::NUMBER:
        case CALCULATOR_BUTTON_TYPE::DECIMAL:
        case CALCULATOR_BUTTON_TYPE::NEGATIVE:
            this->wxButton::SetBackgroundColour(wxColor(50, 50, 50));
            break;
        case CALCULATOR_BUTTON_TYPE::BINARY_OPERATOR:
            this->wxButton::SetBackgroundColour(wxColor(50, 50, 150));
            break;
        case CALCULATOR_BUTTON_TYPE::UNARY_OPERATOR:
            this->wxButton::SetBackgroundColour(wxColor(150, 100, 50));
            break;
        case CALCULATOR_BUTTON_TYPE::CLEAR:
        case CALCULATOR_BUTTON_TYPE::BACKSPACE:
            this->wxButton::SetBackgroundColour(wxColor(150, 50, 50));
            break;
        case CALCULATOR_BUTTON_TYPE::EQUAL:
            this->wxButton::SetBackgroundColour(wxColor(50, 150, 50));
            break;
        case CALCULATOR_BUTTON_TYPE::OTHER:
            this->wxButton::SetBackgroundColour(*wxWHITE);
            break;
    }
    this->wxButton::SetForegroundColour(wxColor(255, 255, 255));
    UpdateFontSize();
    this->wxButton::Layout();
}

#pragma region Event Handlers

/**
 * @brief Handle the mouse enter event.
 * @param event The mouse event
 */
void CalcButtonBase::OnMouseEnter(wxMouseEvent& event)
{
    _isMouseOver = true;
    Refresh();
    event.Skip();
}

/**
 * @brief Handle the mouse leave event.
 * @param event The mouse event
 */
void CalcButtonBase::OnMouseLeave(wxMouseEvent& event)
{
    _isMouseOver = false;
    Refresh();
    event.Skip();
}

/**
 * @brief Handle the custom paint event to draw the button with custom graphics.
 * @param event The paint event
 * @details I did this because I hated the default border and hover effects of wxWidgets buttons.
 * and if you turned off the border, then the button would not show any hover effects at all.
 * so I decided to draw the button myself.  Which allowed me to make it look responsive with font size.
 */
void CalcButtonBase::OnCustomPaint(wxPaintEvent& event)
{
    wxAutoBufferedPaintDC dc(this);
    dc.Clear();
    wxGraphicsContext* gc = wxGraphicsContext::Create(dc);
    if (!gc)
    {
        wxMessageBox("Error: Cannot create graphics context");
        return;
    }
    const int totalWidth = GetSize().GetWidth();
    const int totalHeight = GetSize().GetHeight();
    const int lightnessAdjustment = _isMouseOver ? 130 : 100;
    const wxColour bgColor = this->GetBackgroundColour().ChangeLightness(lightnessAdjustment);
    gc->SetBrush(bgColor);
    gc->SetPen(*wxTRANSPARENT_PEN);
    gc->DrawRectangle(0, 0, totalWidth, totalHeight);

    gc->SetFont(wxFont(_cachedFontSize, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD), this->GetForegroundColour());
    double textWidth, textHeight;
    gc->GetTextExtent(_label, &textWidth, &textHeight);
    gc->DrawText(_label, (totalWidth - textWidth) / 2, (totalHeight - textHeight) / 2);
    delete gc;
}


void CalcButtonBase::OnClick(wxCommandEvent& event)
{
    if (_type == CALCULATOR_BUTTON_TYPE::NUMBER ||
       _type == CALCULATOR_BUTTON_TYPE::DECIMAL ||
       _type == CALCULATOR_BUTTON_TYPE::NEGATIVE ||
       _type == CALCULATOR_BUTTON_TYPE::BINARY_OPERATOR ||
       _type == CALCULATOR_BUTTON_TYPE::UNARY_OPERATOR)
    {
        _display->AppendToDisplay(_label);
    }
    else
    {
        // Handle other button types if needed
        // others should be handled in the derived classes
    }
}

#pragma endregion


/**
 * @brief Calculate the font size based on the button size and label.
 * emulating a responsive design like material-ui buttons \,,/
 */
void CalcButtonBase::UpdateFontSize()
{
    const wxSize size = GetClientSize();
    if (size == _lastSize && _label == _lastLabel)
        return;

    _lastSize = size;
    _lastLabel = _label; // this should never change but for future me...

    _cachedFontSize = GetFontSizeForButton(size);
}

/**
 * @brief Handle the resize event to update the font size!
 * @param event The resize event
 */
void CalcButtonBase::OnResize(wxSizeEvent& event)
{
    UpdateFontSize();
    Refresh();
    event.Skip();
}

/**
 * @brief Use the lookup table to determine the font size for the button based on the button size.
 * @param size The size of the button
 * @return The font size to use for the button
 */
int CalcButtonBase::GetFontSizeForButton(const wxSize& size) {
    const int minDim = std::min(size.GetWidth(), size.GetHeight());
    int chosenFont = NumBreakpoints;
    for (const auto [minSize, fontSize] : FontBreakpoints)
    {
        if (minDim >= minSize) {
            chosenFont = fontSize;
        } else {
            break;
        }
    }
    return chosenFont;
}
