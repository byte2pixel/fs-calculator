#pragma once
#include <wx/wx.h>
#include "CalculatorProcessor.h"
#include "Utility.h"

class CalculatorDisplay final : public wxPanel
{
private:
    int _cachedFontSize = 24;
    wxSize _lastSize;
    wxString _lastLabel;
    bool _needsCleared = true;
    bool _isRadians = true;
    static wxString Sanitize(const wxString& input);
    void UpdateFontSize();
public:
    explicit CalculatorDisplay(wxFrame *frame, int id);
    ~CalculatorDisplay() override = default;
    void DeleteLastCharacter();
    void ClearDisplay();

    CalculatorDisplay(const CalculatorDisplay&) = delete;
    CalculatorDisplay& operator=(const CalculatorDisplay&) = delete;
    CalculatorDisplay(CalculatorDisplay&&) = delete;
    CalculatorDisplay& operator=(CalculatorDisplay&&) = delete;

    void OnRadiansSelected(wxCommandEvent& event);
    void OnDegreesSelected(wxCommandEvent& event);

    void AppendToDisplay(const ButtonData& button);
    void SetSolved(const wxString& result);

    void OnCustomPaint(wxPaintEvent& event);
    void OnResize(wxSizeEvent& event);

    wxDECLARE_EVENT_TABLE();
};
