#pragma once
#include <cstdint>
#include <wx/wx.h>

#include "CalculatorDisplay.h"

enum class CALCULATOR_BUTTON_TYPE : uint8_t
{
    NUMBER,
    UNARY_OPERATOR,
    BINARY_OPERATOR,
    DECIMAL,
    NEGATIVE,
    CLEAR,
    BACKSPACE,
    EQUAL,
    OTHER
};

struct ButtonLayout {
    wxString Label;
    int Id;
    CALCULATOR_BUTTON_TYPE Type;
};

class CalcButtonBase : public wxButton
{
private:
    CALCULATOR_BUTTON_TYPE _type = CALCULATOR_BUTTON_TYPE::OTHER;
    int _buttonId = 0;
    wxString _label;
    int _cachedFontSize = 24;
    wxSize _lastSize;
    wxString _lastLabel;
    bool _isMouseOver = false;
    void UpdateFontSize();
    static int GetFontSizeForButton(const wxSize& size);
protected:
    CalculatorDisplay *_display = nullptr;
    virtual void OnClick(wxCommandEvent& event);
public:
    CalcButtonBase(wxFrame *frame, const ButtonLayout& layout, CalculatorDisplay *display);
    ~CalcButtonBase() override = default;

    CalcButtonBase(const CalcButtonBase&) = delete;
    CalcButtonBase& operator=(const CalcButtonBase&) = delete;
    CalcButtonBase(CalcButtonBase&&) = delete;
    CalcButtonBase& operator=(CalcButtonBase&&) = delete;
    void OnMouseEnter(wxMouseEvent& event);
    void OnMouseLeave(wxMouseEvent& event);
    void OnCustomPaint(wxPaintEvent& event);
    void OnResize(wxSizeEvent& event);

    wxDECLARE_EVENT_TABLE();
};
