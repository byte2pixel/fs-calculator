#pragma once
#include "EquationProvider.h"
#include "wx/wx.h"

class MainWindow final : public wxFrame
{
private:
    EquationProvider _equationProvider = EquationProvider();
public:
    MainWindow();
    ~MainWindow() override;

    MainWindow(const MainWindow&) = delete;
    MainWindow& operator=(const MainWindow&) = delete;
    MainWindow(MainWindow&&) = delete;
    MainWindow& operator=(MainWindow&&) = delete;

    void Initialize();
};
