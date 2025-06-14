#include "MainWindow.h"

#include "ButtonFactory.h"
#include "CalcButtonBase.h"
#include "CalculatorDisplay.h"
#include "ClearButton.h"
#include "DeleteButton.h"
#include "EqualButton.h"
#include "utility.h"

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Mel's Calculator")
{
}

MainWindow::~MainWindow() = default;

/**
 * @brief Initialize the main window and its components
 */
void MainWindow::Initialize()
{
    this->SetBackgroundColour(*wxBLACK);
    wxBoxSizer *topSizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *bottomSizer = new wxBoxSizer(wxHORIZONTAL);
    EquationProvider* equationProvider = new EquationProvider();
    CalculatorDisplay *display = new CalculatorDisplay(this, DISPLAY_ID, equationProvider);
    topSizer->Add(display, 0, wxEXPAND | wxALL, 2);
    topSizer->Add(bottomSizer, 1, wxEXPAND | wxALL, 2);
    wxBoxSizer *column1Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column2Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column3Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column4Sizer = new wxBoxSizer(wxVERTICAL);

    ButtonFactory::CreateColumn1Buttons(this, display, column1Sizer);
    ButtonFactory::CreateColumn2Buttons(this, display, column2Sizer);
    ButtonFactory::CreateColumn3Buttons(this, display, column3Sizer);
    ButtonFactory::CreateColumn4Buttons(this, display, column4Sizer, equationProvider);

    bottomSizer->Add(column1Sizer, 1, wxEXPAND | wxALL, 0);
    bottomSizer->Add(column2Sizer, 1, wxEXPAND | wxALL, 0);
    bottomSizer->Add(column3Sizer, 1, wxEXPAND | wxALL, 0);
    bottomSizer->Add(column4Sizer, 1, wxEXPAND | wxALL, 0);

    this->SetMinClientSize(wxSize(850, 800));
    topSizer->SetSizeHints(this);
    this->SetIcon(wxICON(IDI_ICON1));
    this->SetSizer(topSizer);
    this->Layout(); // <-- virtual function, can be bad to call in the constructor
}
