#include "MainWindow.h"
#include "ButtonFactory.h"
#include "CalcButtonBase.h"
#include "CalculatorDisplay.h"
#include "utility.h"

MainWindow::MainWindow() : wxFrame(nullptr, wxID_ANY, "Mel's Calculator")
{
    _equationProvider = new CalculatorProcessor();
    _display = nullptr;
}

MainWindow::~MainWindow()
{
    // Clean up resources if needed
    // Note: wxWidgets handles most cleanup automatically
    if (_equationProvider)
    {
        delete _equationProvider;
        _equationProvider = nullptr;
    }
    if (_display)
    {
        delete _display;
        _display = nullptr;
    }
}

/**
 * @brief Initialize the main window and its components
 */
void MainWindow::Initialize()
{
    this->SetBackgroundColour(*wxBLACK);
    wxBoxSizer *topSizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *bottomSizer = new wxBoxSizer(wxHORIZONTAL);
    _display = new CalculatorDisplay(this, DISPLAY_ID, _equationProvider);
    topSizer->Add(_display, 0, wxEXPAND | wxALL, 2);
    topSizer->Add(bottomSizer, 1, wxEXPAND | wxALL, 2);
    wxBoxSizer *column1Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column2Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column3Sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *column4Sizer = new wxBoxSizer(wxVERTICAL);

    ButtonFactory::CreateColumn1Buttons(this, _display, column1Sizer);
    ButtonFactory::CreateColumn2Buttons(this, _display, column2Sizer);
    ButtonFactory::CreateColumn3Buttons(this, _display, column3Sizer);
    ButtonFactory::CreateColumn4Buttons(this, _display, column4Sizer, _equationProvider);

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
