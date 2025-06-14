#pragma once
#include "CalculatorDisplay.h"

#include <cstdint>
#include <wx/wx.h>


class CalcButtonBase : public wxButton
{
private:
    ButtonData _button;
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
    CalcButtonBase(wxFrame *frame, const ButtonData& button, CalculatorDisplay *display);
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
