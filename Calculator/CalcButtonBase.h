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
    /**
     * @brief Calculate the font size based on the button size and label.
     * emulating a responsive design.
     */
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

    /**
     * @brief Get the button data.
     * @return The button data
	 */
    const ButtonData& GetButtonData() const { return _button; }

    /**
     * @brief Handle the mouse enter event.
     * This will set the mouse over state and refresh the button.
     * @param event The mouse event
     */
    void OnMouseEnter(wxMouseEvent& event);
    /**
     * @brief Handle the mouse leave event.
     * This will reset the mouse over state and refresh the button.
     * @param event The mouse event
     */
    void OnMouseLeave(wxMouseEvent& event);

    /**
     * @brief Custom paint event handler.
     * @param event The paint event
     * @details I did this because I hated the default border and hover effects of wxWidgets buttons.
     * and if you turned off the border, then the button would not show any hover effects at all.
     * so I decided to draw the button myself.  Which allowed me to make it look responsive with font size.
     */
    void OnCustomPaint(wxPaintEvent& event);

    /**
     * @brief Handle the resize event to update the font size if needed.
     * @param event The resize event
     */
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
