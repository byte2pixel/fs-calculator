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

    /**
     * @brief Sanitize the input string by removing spaces.
     * @param input The input string to sanitize.
     * @return The sanitized string without spaces.
     */
    static wxString Sanitize(const wxString& input);

    /**
     * @brief Calculate the font size based on the button size and label.
     * emulating a responsive design like material-ui buttons \,,/
     */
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

    /**
     * @brief Sets radian mode for the display. so the HUD can be updated accordingly.
     */
    void OnRadiansSelected();

    /**
     * @brief Sets degree mode for the display. so the HUD can be updated accordingly.
     */
    void OnDegreesSelected();

    /**
     * @brief Updates the display with the last button that was press.
     * @param button The button data to append to the display.
     */
    void AppendToDisplay(const ButtonData& button);

    /**
     * Sets the display to show the current solution.
     * also tells the display to clear the next time it is updated.
     * @param result the result of the equation.
     */
    void SetSolved(const wxString& result);

    /**
     * @brief Custom paint event handler for the display.
     * This allows me to track which button is hovered over and highlight it.
     * As well as control where the equation is displayed and where the mode is displayed.
     * @param event The paint event.
     */
    void OnCustomPaint(wxPaintEvent& event);

    /**
     * @brief Handles the resize event for the display.
     * This updates the font size and layout based on the new size.
     * @param event The size event.
     * @note there is a lookup table for the font size based on if the display is a certain size.
     */
    void OnResize(wxSizeEvent& event);

    wxDECLARE_EVENT_TABLE();
};
