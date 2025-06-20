#pragma once
#include "CalcButtonBase.h"

class DeleteButton final : public CalcButtonBase
{
private:
public:
    DeleteButton(wxFrame* frame, const ButtonData& data, CalculatorDisplay* display);
    ~DeleteButton() override = default;
    DeleteButton(const DeleteButton&) = delete;
    DeleteButton& operator=(const DeleteButton&) = delete;
    DeleteButton(DeleteButton&&) = delete;
    DeleteButton& operator=(DeleteButton&&) = delete;

    /**
     * @brief Handle the click event for the button.
     * Deletes the last character in the display.
     * @param event The mouse event
     * @note This overrides the base class since the delete button has a different behavior.
     */
    void OnClick(wxMouseEvent& event) override;
    /**
     * @brief Handle the keyboard key event for the button.
     * Deletes the last character in the display.
     */
    void OnKeyboardKey() override;

    wxDECLARE_EVENT_TABLE();
};
