#pragma once
#include <wx/wx.h>

#include "Utility.h"

class CalculatorDisplay final : public wxTextCtrl
{
private:
    wxString _displayText;
    wxString _equationText;
    bool _hasSolved = false;
public:
    explicit CalculatorDisplay(wxFrame *frame, int id, const wxString& initialText = "");
    ~CalculatorDisplay() override = default;
    void DeleteLastCharacter();
    void ClearDisplay();

    CalculatorDisplay(const CalculatorDisplay&) = delete;
    CalculatorDisplay& operator=(const CalculatorDisplay&) = delete;
    CalculatorDisplay(CalculatorDisplay&&) = delete;
    CalculatorDisplay& operator=(CalculatorDisplay&&) = delete;

    void AppendToDisplay(const ButtonData& button);
    [[nodiscard]] const wxString& GetEquationText() const;
    void SetSolved();
};
