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

    void Initialize();

    void OnRadiansSelected(wxCommandEvent& event);
    void OnDegreesSelected(wxCommandEvent& event);
    void OnClearSelected(wxCommandEvent& event);
    void OnDeleteSelected(wxCommandEvent& event);
    void OnKeyDown(wxKeyEvent& event);
    wxDECLARE_EVENT_TABLE();
};
