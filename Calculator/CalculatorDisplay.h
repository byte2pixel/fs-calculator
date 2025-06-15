#pragma once
#include <wx/wx.h>
#include <wx/msw/textctrl.h>

#include "CalculatorProcessor.h"
#include "Utility.h"

class CalculatorDisplay final : public wxTextCtrl
{
private:
    bool _needsCleared = true;
    static wxString Sanitize(const wxString& input);
public:
    explicit CalculatorDisplay(wxFrame *frame, int id);
    ~CalculatorDisplay() override = default;
    void DeleteLastCharacter();
    void ClearDisplay();

    CalculatorDisplay(const CalculatorDisplay&) = delete;
    CalculatorDisplay& operator=(const CalculatorDisplay&) = delete;
    CalculatorDisplay(CalculatorDisplay&&) = delete;
    CalculatorDisplay& operator=(CalculatorDisplay&&) = delete;

    void AppendToDisplay(const ButtonData& button);
    void SetSolved(const wxString& result);
};
