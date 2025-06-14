#pragma once
#include <wx/wx.h>

class CalculatorDisplay final : public wxTextCtrl
{
private:
    wxString _displayText;
    wxString _equationText;
public:
    explicit CalculatorDisplay(wxFrame *frame, int id, const wxString& initialText = "");
    ~CalculatorDisplay() override = default;
    void DeleteLastCharacter();
    void ClearDisplay();

    CalculatorDisplay(const CalculatorDisplay&) = delete;
    CalculatorDisplay& operator=(const CalculatorDisplay&) = delete;
    CalculatorDisplay(CalculatorDisplay&&) = delete;
    CalculatorDisplay& operator=(CalculatorDisplay&&) = delete;

    void AppendToDisplay(const wxString& text);
    [[nodiscard]] const wxString& GetEquationText() const;
};
