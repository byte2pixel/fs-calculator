#include "wx/wx.h"
#include <wx/gdicmn.h>
#include "CalculatorDisplay.h"

#include <wx/dcbuffer.h>
#include <wx/graphics.h>

#include "Utility.h"

wxBEGIN_EVENT_TABLE(CalculatorDisplay, wxPanel)
    EVT_PAINT(CalculatorDisplay::OnCustomPaint)
    EVT_SIZE(CalculatorDisplay::OnResize)
wxEND_EVENT_TABLE()

namespace {
    wxString DegreesMode = "DEG";
    wxString RadiansMode = "RAD";
}

wxString CalculatorDisplay::Sanitize(const wxString& input)
{
    wxString sanitized = input;
    sanitized.Replace(" ", "");
    return sanitized;
}

CalculatorDisplay::CalculatorDisplay(wxFrame* frame, const int id) :
    wxPanel(frame, id, wxDefaultPosition, wxDefaultSize)
{
    wxPanel::SetBackgroundStyle(wxBG_STYLE_PAINT);
    wxPanel::SetMinSize(wxSize(50,50));
    _needsCleared = true;
    CalculatorProcessor::GetInstance()->ClearEquation();
    wxPanel::SetFont(wxFont(24, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
    wxPanel::SetBackgroundColour(wxColour(18, 18, 18));
    wxPanel::SetForegroundColour(wxColour(43, 210, 171));
}

void CalculatorDisplay::DeleteLastCharacter()
{
    const wxString label = CalculatorProcessor::GetInstance()->DeleteLastCharacter();
    Refresh();
}

void CalculatorDisplay::ClearDisplay()
{
    CalculatorProcessor::GetInstance()->ClearEquation();
    _needsCleared = true;
    Refresh();
}

void CalculatorDisplay::OnRadiansSelected(wxCommandEvent& event)
{
    _isRadians = true;
    Refresh();
}

void CalculatorDisplay::OnDegreesSelected(wxCommandEvent& event)
{
    _isRadians = false;
    Refresh();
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
    CalculatorProcessor::GetInstance()->AddToEquation(button);
    Refresh();
}

void CalculatorDisplay::SetSolved(const wxString& result)
{
    CalculatorProcessor::GetInstance()->SetEquation(result);
    _needsCleared = true;
    Refresh();
    Update();
}

void CalculatorDisplay::OnCustomPaint(wxPaintEvent& event)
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
    const wxColour bgColor = this->GetBackgroundColour();
    gc->SetBrush(bgColor);
    gc->SetPen(*wxTRANSPARENT_PEN);
    gc->DrawRectangle(0, 0, totalWidth, totalHeight);
    gc->SetFont(wxFont(_cachedFontSize, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD), this->GetForegroundColour());
    double textWidth, textHeight;
    const wxString label = Sanitize(CalculatorProcessor::GetInstance()->GetEquation());
    gc->GetTextExtent(label, &textWidth, &textHeight);
    gc->DrawText(label, totalWidth - textWidth - 5, (totalHeight - textHeight) / 2);
    if (_isRadians)
    {

        gc->SetFont(wxFont(_cachedFontSize/4, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD), this->GetForegroundColour());
        gc->GetTextExtent(RadiansMode, &textWidth, &textHeight);
        gc->DrawText(RadiansMode, 5, totalHeight - textHeight - 5);
    }
    else
    {
        gc->SetFont(wxFont(_cachedFontSize/4, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD), this->GetForegroundColour());
        gc->GetTextExtent(DegreesMode, &textWidth, &textHeight);
        gc->DrawText(DegreesMode, 5, totalHeight - textHeight - 5);
    }
    delete gc;
}

void CalculatorDisplay::OnResize(wxSizeEvent& event)
{
    UpdateFontSize();
    Refresh();
}

/**
 * @brief Calculate the font size based on the button size and label.
 * emulating a responsive design like material-ui buttons \,,/
 */
void CalculatorDisplay::UpdateFontSize()
{
    const wxSize size = GetClientSize();
    const wxString label = CalculatorProcessor::GetInstance()->GetEquation();
    if (size == _lastSize && label == _lastLabel)
        return;

    _lastSize = size;
    _lastLabel = label; // this should never change but for future me...

    _cachedFontSize = FontUtils::GetResponsiveFontSize(size);
}
