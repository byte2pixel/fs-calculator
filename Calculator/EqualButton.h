#pragma once
#include "CalcButtonBase.h"

class EqualButton final : public CalcButtonBase
{
public:
    EqualButton(wxFrame* frame, const ButtonData& data, CalculatorDisplay* display);
    ~EqualButton() override = default;
    EqualButton(const EqualButton&) = delete;
    EqualButton& operator=(const EqualButton&) = delete;
    EqualButton(EqualButton&&) = delete;
    EqualButton& operator=(EqualButton&&) = delete;

    /**
     * @brief Handle the click event for the button.
     * Evaluates the expression in the display.
     * @param event The mouse event
     * @note This overrides the base class since the equal button has a different behavior.
     */
    void OnClick(wxMouseEvent& event) override;
    void OnKeyboardKey() override;

    wxDECLARE_EVENT_TABLE();
};
