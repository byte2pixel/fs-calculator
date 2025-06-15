#pragma once
#include "wx/wx.h"
#include "CalculatorDisplay.h"
#include "CalculatorProcessor.h"

class MainWindow final : public wxFrame
{
private:
    CalculatorProcessor* _equationProvider;
    CalculatorDisplay* _display;
public:
    MainWindow();
    ~MainWindow() override;

    MainWindow(const MainWindow&) = delete;
    MainWindow& operator=(const MainWindow&) = delete;
    MainWindow(MainWindow&&) = delete;
    MainWindow& operator=(MainWindow&&) = delete;

    void Initialize();
};
