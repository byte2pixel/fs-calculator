#pragma once
#include "wx/wx.h"
#include "CalculatorDisplay.h"

class MainWindow final : public wxFrame
{
private:
    CalculatorDisplay* _display;
public:
    MainWindow();
    ~MainWindow() override;

    MainWindow(const MainWindow&) = delete;
    MainWindow& operator=(const MainWindow&) = delete;
    MainWindow(MainWindow&&) = delete;
    MainWindow& operator=(MainWindow&&) = delete;

    /**
     * @brief Initializes the main window.
     */
    void Initialize();

    /**
     * Handles the close event.
     * Fired when the menu item shortcut specified by `\tCtrl+Q`
     * @param event the event that triggered this function
     */
    void OnClose(wxCommandEvent& event);

    /**
     * Handles the "about" event.
     * Fired when the menu item shortcut specified by `\tCtrl+A`
     * @param event the event that triggered this function
     */
    void OnAbout(wxCommandEvent& event);

    /**
     * Handles the help event.
     * Fired when the menu item shortcut specified by `\tF1`
     * @param event the event that triggered this function
     */
    void OnHelp(wxCommandEvent& event);

    /**
     * Handles switching to radians mode.
     * Fired when R button from the menu item shortcut specified by `\tR`
     * @param event the event that triggered this function
     */
    void OnRadiansSelected(wxCommandEvent& event);
    /**
     * Handles switching to degrees mode.
     * Fired when D button from the menu item shortcut specified by `\tD`
     * @param event the event that triggered this function
     */
    void OnDegreesSelected(wxCommandEvent& event);
    /**
     * Handles clearing the display.
     * Fired when ESC button from the menu item shortcut specified by `\tEsc`
     * @param event the event that triggered this function
     */
    void OnClearSelected(wxCommandEvent& event);
    /**
     * Handles deleting the last character from the display.
     * Fired when Backspace button from the menu item shortcut specified by `\tBackspace`
     * @param event the event that triggered this function
     */
    void OnDeleteSelected(wxCommandEvent& event);
    /**
     * Handles the event when a button is clicked.
     * Routes the appropriate button click to the display.
     * uses the keycode was clicked to determine the button.
     * Sometimes has to see if shift was pressed to determine the button.
     * @param event the event that triggered this function
     */
    void OnKeyDown(wxKeyEvent& event);
    wxDECLARE_EVENT_TABLE();
};
