#pragma once
#include "CalcButtonBase.h"

class ClearButton final : public CalcButtonBase
{
private:
public:
    ClearButton(wxFrame* frame, const ButtonData& data, CalculatorDisplay* display);
    ~ClearButton() override = default;
    ClearButton(const ClearButton&) = delete;
    ClearButton& operator=(const ClearButton&) = delete;
    ClearButton(ClearButton&&) = delete;
    ClearButton& operator=(ClearButton&&) = delete;

    /**
     * @brief Handle the click event for the button.
     * Clears the display.
     * @param event The mouse event
     * @note This overrides the base class since the clear button has a different behavior.
     */
    void OnClick(wxMouseEvent& event) override;
    /**
     * @brief Handle the keyboard key event for the button.
     * Clears the display.
     */
    void OnKeyboardKey() override;

    wxDECLARE_EVENT_TABLE();
};
