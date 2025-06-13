#pragma once
#include <string>
#include <wx/wx.h>

class CalculatorDisplay final : public wxTextCtrl
{
private:
    std::string _displayText;
    std::string _equationText;
public:
    explicit CalculatorDisplay(wxFrame *frame, int id, const wxString& initialText = "");
    ~CalculatorDisplay() override = default;

    CalculatorDisplay(const CalculatorDisplay&) = delete;
    CalculatorDisplay& operator=(const CalculatorDisplay&) = delete;
    CalculatorDisplay(CalculatorDisplay&&) = delete;
    CalculatorDisplay& operator=(CalculatorDisplay&&) = delete;

};
