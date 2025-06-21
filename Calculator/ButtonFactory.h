#pragma once
#include <wx/wx.h>
#include "CalcButtonBase.h"

struct ButtonLayoutData
{
    wxString Name;
    int Proportion = 1;
    int Flag = wxEXPAND | wxALL;
    int Border = 2;
};

class ButtonFactory
{
private:
    static std::map<wxString, CalcButtonBase*> _buttons;

    /**
     * @brief Applies a layout to the buttons in the calculator.
     * @param frame The parent frame for the buttons.
     * @param display The display.
     * @param sizer The sizer to add the buttons to.
     * @param layoutData The layout data containing button names and their properties.
     */
    static void ApplyLayout(wxFrame* frame, CalculatorDisplay *display, wxBoxSizer* sizer, const std::vector<ButtonLayoutData>& layoutData);

    /**
     * @brief Creates a button by its name.
     * @param frame The parent frame for the button.
     * @param name The name of the button to create.
     * @param display The display to associate with the button.
     * @return A pointer to the created button, or nullptr if it could not be created.
     */
    static CalcButtonBase* CreateButtonByName(wxFrame* frame, const wxString& name, CalculatorDisplay* display);

    /**
     * @brief The generic button creation function.
     * @param frame The parent frame for the button.
     * @param buttonData The data for the button to create.
     * @param display The display to associate with the button.
     * @return A pointer to the created button.
     */
    static CalcButtonBase* CreateButton(wxFrame* frame, const ButtonData& buttonData, CalculatorDisplay* display);

public:
    /**
     * @brief Creates buttons for the first column of the calculator.
     * @param frame The parent frame for the buttons.
     * @param display The display.
     * @param sizer The sizer to add the buttons to.
     */
    static void CreateColumn1Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);

    /**
     * @brief Creates buttons for the second column of the calculator.
     * @param frame The parent frame for the buttons.
     * @param display The display.
     * @param sizer The sizer to add the buttons to.
     */
    static void CreateColumn2Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);

    /**
     * @brief Creates buttons for the 3rd column of the calculator.
     * @param frame The parent frame for the buttons.
     * @param display The display.
     * @param sizer The sizer to add the buttons to.
     */
    static void CreateColumn3Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);

    /**
     * @brief Creates buttons for the 4th column of the calculator.
     * @param frame The parent frame for the buttons.
     * @param display The display.
     * @param sizer The sizer to add the buttons to.
     */
    static void CreateColumn4Buttons(wxFrame* frame, CalculatorDisplay* display, wxBoxSizer* sizer);

    /**
     * @brief Finds a button by its name.
     * @param name The name of the button to find.
     * @return A pointer to the button if found, or nullptr if not found.
     * @note This is used for keyboard shortcuts to allow the event to be routed to the correct button.
     */
    static CalcButtonBase* FindButtonByName(const wxString& name);

    /**
	 * @brief Resets the buttons map.
	 * @note This is primarily used for testing purposes to ensure a clean state.
	 */
    static void Reset();
};
