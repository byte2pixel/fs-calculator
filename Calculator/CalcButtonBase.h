#pragma once
#include "CalculatorDisplay.h"

#include <cstdint>
#include <wx/wx.h>


class CalcButtonBase : public wxPanel
{
private:
    ButtonData _button;
    int _cachedFontSize = 24;
    wxSize _lastSize;
    wxString _lastLabel;
    bool _isMouseOver = false;
    void UpdateFontSize();
protected:
    CalculatorDisplay *_display = nullptr;
    /**
     * @brief Handle the click event for the button.
     * This will append the button's data to the display.
     * @param event The command event
     * @note This is a virtual function that can be overridden in derived classes.
     * For example the EqualButton will override this to calculate the result.
     */
    virtual void OnClick(wxMouseEvent& event);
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

    /**
     * @brief Handle the keyboard key event for the button.
     * This will append the button's data to the display.
     * @note This is a virtual function that can be overridden in derived classes.
     * For example the EqualButton will override this to calculate the result.
     */
    virtual void OnKeyboardKey();

    wxDECLARE_EVENT_TABLE();
};
